#include "PracticumLayer.h"

#include "Core/Application.h"

#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Shader.h"

#include <imgui.h>
#include <implot.h>

#include <glm/glm.hpp>

#include <cmath>

#include <MariadbConnector/include/mariadb/conncpp.hpp>

#include <print>
#include <iostream>
#include <thread>

#include "Data/Data.h"

PracticumLayer::PracticumLayer()
	:m_Database({})
{
	Core::Application::Get().GetSpecification().UseDockspace = true;
	m_Database = Database{ Connector{
		.Host = "jdbc:mariadb://localhost:3316/practicum3",
		.User = "root",
		.Password = "root",
	} };

	m_Database.Init();

	std::thread([&] {
		auto brandData = m_Database.GetData<BrandData>();
		auto modelData = m_Database.GetData<ModelData>();

		s_TaskQueue.Submit([&, brandData, modelData]() {
			m_World.defer_begin();

			for (auto& brand : brandData.rows) {
				auto brandEntity = m_World.entity(brand.Name.c_str())
					.set<Brand>(brand);

				for (auto& model : modelData.rows) {
					if (model.BrandID == brand.ID) {
						std::string entityName = model.Name + std::to_string(model.ID);
						m_World.entity(entityName.c_str())
							.set<Model>(model)
							.add(flecs::ChildOf, brandEntity);
					}
				}
			}

			m_World.defer_end();

			s_Loaded = true;
		});

	}).detach();

	m_World.observer<Model>()
		.event(flecs::OnAdd)
		.each([](flecs::entity e, Model& model) {
			std::cout << "Model added: " << model.Name << " (Type: " << model.Type << ")" << " BrandID : " << model.BrandID << std::endl;
	});
}

PracticumLayer::~PracticumLayer()
{
	m_Database.Shutdown();
}

void PracticumLayer::OnUpdate(float ts) {
	s_TaskQueue.Execute();

	if (!m_World.is_deferred())
		m_World.progress(ts);
}
void PracticumLayer::OnRender()
{
	if (m_World.count<Brand>() == 0) {
		return;
	}

	ImGui::Begin("Brands");

	m_World.each<Brand>([this](flecs::entity e, Brand& brand) {
		if (ImGui::Selectable(brand.Name.c_str(), m_SelectedBrand == e)) {
			m_SelectedBrand = e;
		}
	});

	ImGui::End();

	if (m_SelectedBrand.is_valid() && m_SelectedBrand.has<Brand>()) {
		const Brand& brand = m_SelectedBrand.get<Brand>();

		ImGui::Begin("Brand Detail");
		ImGui::Separator();
		ImGui::Text("Name: %s", brand.Name.c_str());
		ImGui::Text("City: %s", brand.City.c_str());
		ImGui::Text("Country: %s", brand.Country.c_str());
		ImGui::Separator();

		if (ImGui::Button("New Model")) {
			ImGui::OpenPopup("CreateModelPopup");
		}

		if (ImGui::BeginPopup("CreateModelPopup")) {
			static char nameBuf[64] = "";
			static char typeBuf[64] = "";
			static int pkValue = 100;

			ImGui::InputText("Model Name", nameBuf, IM_ARRAYSIZE(nameBuf));
			ImGui::InputText("Model Type", typeBuf, IM_ARRAYSIZE(typeBuf));
			ImGui::InputInt("Pk", &pkValue);

			if (ImGui::Button("Create")) {
				Model newModel{};
				newModel.Name = nameBuf;
				newModel.Type = typeBuf;
				newModel.Pk = pkValue;
				newModel.BrandID = brand.ID;

				//// --- Add to database ---
				m_Database.CallInsertProcedure<Model>("CALL MakeCar(?, ?, ?, ?)", newModel);

				std::string entityName = newModel.Name + std::to_string(newModel.ID);
				m_World.entity(entityName.c_str())
					.set<Model>(newModel)
					.add(flecs::ChildOf, m_SelectedBrand);

				nameBuf[0] = '\0';
				typeBuf[0] = '\0';
				pkValue = 100;

				ImGui::CloseCurrentPopup();
			}
			ImGui::SameLine();
			if (ImGui::Button("Cancel")) {
				ImGui::CloseCurrentPopup();
			}

			ImGui::EndPopup();
		}

		ImGui::End();

		ImGui::Begin("Selected Brand Image");

		if (brand.Texture && brand.Texture->GetTextureID() != 0) {
			const float boxSize = 512.0f;

			float texWidth = static_cast<float>(brand.Texture->GetWidth());
			float texHeight = static_cast<float>(brand.Texture->GetHeight());

			float scale = std::min(boxSize / texWidth, boxSize / texHeight);

			float displayWidth = texWidth * scale;
			float displayHeight = texHeight * scale;

			ImGui::BeginChild("ImageBox", ImVec2(boxSize, boxSize), false, ImGuiWindowFlags_AlwaysUseWindowPadding);
			ImVec2 avail = ImGui::GetContentRegionAvail();
			ImVec2 offset((avail.x - displayWidth) * 0.5f, (avail.y - displayHeight) * 0.5f);
			ImGui::SetCursorPos(offset);

			ImGui::Image(
				(ImTextureID)(uintptr_t)brand.Texture->GetTextureID(),
				ImVec2(displayWidth, displayHeight)
			);
			ImGui::EndChild();
		}
		else {
			ImGui::TextDisabled("No image available for selected brand");
		}

		ImGui::End();

		ImGui::Begin("Models");

		m_World.each<Model>([&](flecs::entity e, Model& model) {
			if (e.has(flecs::ChildOf, m_SelectedBrand)) {
				ImGui::PushID((int)e.id());

				ImGui::Columns(2, nullptr, false);
				ImGui::SetColumnWidth(0, 250.0f);

				if (ImGui::Selectable((model.Name + " " + model.Type).c_str(), m_SelectedModel == e, 0, ImVec2(0, 0))) {
					m_SelectedModel = e;
				}

				ImGui::NextColumn();

				if (ImGui::SmallButton("Delete")) {
					ImGui::OpenPopup("ConfirmDeleteModel");
				}

				if (ImGui::BeginPopup("ConfirmDeleteModel")) {
					ImGui::Text("Delete model '%s'?", model.Name.c_str());
					if (ImGui::Button("Yes")) {
						m_Database.CallDeleteProcedure<Model>("CALL DeleteCar(?)", model);

						s_TaskQueue.Submit([del = e] {
							del.destruct();
						});

						if (m_SelectedModel == e)
							m_SelectedModel = {};

						ImGui::CloseCurrentPopup();
					}
					ImGui::SameLine();
					if (ImGui::Button("Cancel")) {
						ImGui::CloseCurrentPopup();
					}
					ImGui::EndPopup();
				}

				ImGui::Columns(1);
				ImGui::PopID();
			}
			});

		ImGui::End();


		static int powerDisplayMode = 0;

		ImGui::Begin("ModelData");
		ImGui::Text("Power Display:");
		ImGui::SameLine();
		ImGui::RadioButton("Pk", &powerDisplayMode, 0);
		ImGui::SameLine();
		ImGui::RadioButton("Kw", &powerDisplayMode, 1);
		ImGui::Separator();

		if (m_SelectedModel.is_valid() && m_SelectedModel.has<Model>()) {
			auto& model = m_SelectedModel.get_mut<Model>();

			ImGui::Text("Model Name: %s", model.Name.c_str());
			ImGui::Text("Type: %s", model.Type.c_str());
 
			int displayPower = (powerDisplayMode == 1) ? static_cast<int>(model.Pk / 1.362f) : model.Pk;

			if (powerDisplayMode == 1) {
				ImGui::Text("Power: %d kW", displayPower);
			}
			else {
				ImGui::Text("Power: %d Pk", displayPower);
			}

			if (ImGui::Button("Change Pk")) {
				ImGui::OpenPopup("ChangePkPopup");
			}

			if (ImGui::BeginPopup("ChangePkPopup")) {
				static int newPk = model.Pk;
				ImGui::InputInt("New Pk", &newPk);

				if (ImGui::Button("Apply")) {
					model.Pk = newPk;
					m_Database.CallProcedure<Model>("CALL UpdatePk(?, ?)", model);
					ImGui::CloseCurrentPopup();
				}
				ImGui::SameLine();
				if (ImGui::Button("Cancel")) {
					ImGui::CloseCurrentPopup();
				}

				ImGui::EndPopup();
			}
		}
		ImGui::End();

	}
}
