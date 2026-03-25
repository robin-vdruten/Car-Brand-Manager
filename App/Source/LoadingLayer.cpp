#include "LoadingLayer.h"


#include "Core/Application.h"

#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Shader.h"

#include <glm/glm.hpp>

#include <imgui.h>
#include <implot.h>

#include "PracticumLayer.h"

#include <print>

LoadingLayer::LoadingLayer()
{
	m_Shader = Renderer::Shader::Create("shader", "Shaders/Vertex.glsl", "Shaders/Fragment.glsl");
	glCreateVertexArrays(1, &m_VertexArray);
	glCreateBuffers(1, &m_VertexBuffer);

	struct Vertex
	{
		glm::vec2 Position;
		glm::vec2 TexCoord;
	};

	Vertex vertices[] = {
		{ {-1.0f, -1.0f }, { 0.0f, 0.0f } },  // Bottom-left
		{ { 3.0f, -1.0f }, { 2.0f, 0.0f } },  // Bottom-right
		{ {-1.0f,  3.0f }, { 0.0f, 2.0f } }   // Top-left
	};

	glNamedBufferData(m_VertexBuffer, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Bind the VBO to VAO at binding index 0
	glVertexArrayVertexBuffer(m_VertexArray, 0, m_VertexBuffer, 0, sizeof(Vertex));

	// Enable attributes
	glEnableVertexArrayAttrib(m_VertexArray, 0); // position
	glEnableVertexArrayAttrib(m_VertexArray, 1); // uv

	// Format: location, size, type, normalized, relative offset
	glVertexArrayAttribFormat(m_VertexArray, 0, 2, GL_FLOAT, GL_FALSE, static_cast<GLuint>(offsetof(Vertex, Position)));
	glVertexArrayAttribFormat(m_VertexArray, 1, 2, GL_FLOAT, GL_FALSE, static_cast<GLuint>(offsetof(Vertex, TexCoord)));

	// Link attribute locations to binding index 0
	glVertexArrayAttribBinding(m_VertexArray, 0, 0);
	glVertexArrayAttribBinding(m_VertexArray, 1, 0);

	m_RenderTexture = Renderer::CreateTexture(1280, 720);
	m_Framebuffer = Renderer::CreateFramebufferWithTexture(m_RenderTexture);
}

LoadingLayer::~LoadingLayer()
{
	glDeleteVertexArrays(1, &m_VertexArray);
	glDeleteBuffers(1, &m_VertexBuffer);

	if (m_Framebuffer.Handle != 0)
		glDeleteFramebuffers(1, &m_Framebuffer.Handle);
	if (m_RenderTexture.Handle != 0)
		glDeleteTextures(1, &m_RenderTexture.Handle);
}

void LoadingLayer::OnUpdate(float ts) 
{
	if (PracticumLayer::IsLoaded())
	{
		Core::Application::Get().QueueEvent([]() {
			Core::Application::Get().PopLayer<LoadingLayer>();
		});
	}
}

void LoadingLayer::OnRender()
{

	ImGuiWindowFlags windowFlags =
		ImGuiWindowFlags_NoTitleBar |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoDocking |
		ImGuiWindowFlags_NoScrollbar |
		ImGuiWindowFlags_NoScrollWithMouse |
		ImGuiWindowFlags_NoNavFocus;

    ImGui::Begin("Loading", nullptr, windowFlags);

	ImVec2 viewportSize = ImGui::GetContentRegionAvail();

	if (viewportSize.x > 0 && viewportSize.y > 0 &&
		(static_cast<uint32_t>(viewportSize.x) != m_RenderTexture.Width ||
			static_cast<uint32_t>(viewportSize.y) != m_RenderTexture.Height))
	{
		if (m_Framebuffer.Handle != 0)
			glDeleteFramebuffers(1, &m_Framebuffer.Handle);
		if (m_RenderTexture.Handle != 0)
			glDeleteTextures(1, &m_RenderTexture.Handle);

		m_RenderTexture = Renderer::CreateTexture(static_cast<int>(viewportSize.x), static_cast<int>(viewportSize.y));
		m_Framebuffer = Renderer::CreateFramebufferWithTexture(m_RenderTexture);
	}

	if (m_Framebuffer.Handle != 0 && m_RenderTexture.Handle != 0)
	{
		m_Shader->Bind();

		glUniform1f(0, Core::Application::GetTime());
		glUniform2f(1, static_cast<float>(m_RenderTexture.Width), static_cast<float>(m_RenderTexture.Height));

		glViewport(0, 0, m_RenderTexture.Width, m_RenderTexture.Height);
		glBindFramebuffer(GL_FRAMEBUFFER, m_Framebuffer.Handle);
		glBindVertexArray(m_VertexArray);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		auto fbSize = Core::Application::Get().GetFramebufferSize();
		glViewport(0, 0, static_cast<int>(fbSize.x), static_cast<int>(fbSize.y));

		ImGui::Image(reinterpret_cast<ImTextureID>(reinterpret_cast<void*>(static_cast<uintptr_t>(m_RenderTexture.Handle))),
			ImVec2(static_cast<float>(m_RenderTexture.Width), static_cast<float>(m_RenderTexture.Height)),
			ImVec2(0, 1), ImVec2(1, 0));
	}

	ImGui::End();
}