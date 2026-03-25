#pragma once

#include <stdint.h>
#include <vector>

#include "Core/Layer.h"
#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Shader.h"

#include <flecs/flecs.h>

#include "Database/Database.h"

#include "Common/TaskQueue.h"


class PracticumLayer : public Core::Layer
{
public:
	PracticumLayer();
	virtual ~PracticumLayer();

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;

	static bool IsLoaded()
	{
		return s_Loaded.load(std::memory_order_relaxed);
	}

private:
	Database m_Database;

	flecs::world m_World;
	flecs::entity m_SelectedBrand;
	flecs::entity m_SelectedModel;

	inline static std::atomic<bool> s_Loaded = false;
};
