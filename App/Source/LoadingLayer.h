#pragma once

#include <stdint.h>
#include <vector>

#include "Core/Layer.h"
#include "Core/Renderer/Renderer.h"
#include "Core/Renderer/Shader.h"


class LoadingLayer : public Core::Layer
{
public:
	LoadingLayer();
	virtual ~LoadingLayer();

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;
private:
	std::shared_ptr<Renderer::Shader> m_Shader;

	uint32_t m_VertexArray = 0;
	uint32_t m_VertexBuffer = 0;

	Renderer::Texture m_RenderTexture = {};
	Renderer::Framebuffer m_Framebuffer = {};
};
