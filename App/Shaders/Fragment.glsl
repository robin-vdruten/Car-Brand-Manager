#version 460 core

// Created by anatole duprat - XT95/2013
// License Creative Commons Attribution-NonCommercial-ShareAlike 3.0 Unported License.
// https://www.shadertoy.com/view/MdX3zr

layout (location = 0) out vec4 fragColor;

layout(location = 0) in vec2 v_TexCoord;

layout(location = 0) uniform float iTime;
layout(location = 1) uniform vec2 iResolution;

const float pi = 3.1415;


void main()
{
	vec2 fragCoord = gl_FragCoord.xy;

float radius = 0.3;
	float lineWidth = 5.0; // in pixels
	float glowSize = 5.0; // in pixels
    
    float pixelSize = 1.0/min(iResolution.x, iResolution.y);
	lineWidth *= pixelSize;
	glowSize *= pixelSize;
    glowSize *= 2.0;
    
  	vec2 uv = (fragCoord.xy / iResolution.xy)-0.5;
    uv.x *= iResolution.x/iResolution.y;
    
    float len = length(uv);
	float angle = atan(uv.y, uv.x);
    
	float fallOff = fract(-0.5*(angle/pi)-iTime*0.5);
    
    lineWidth = (lineWidth-pixelSize)*0.5*fallOff;
	float color = smoothstep(pixelSize, 0.0, abs(radius - len) - lineWidth)*fallOff;
	color += smoothstep(glowSize*fallOff, 0.0, abs(radius - len) - lineWidth)*fallOff*0.5;    
    
	fragColor = vec4(color);

}
