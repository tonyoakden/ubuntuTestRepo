#include <sys/resource.h>
#include <glad/glad.h>
#include<GLFW/glfw3.h>


#include<iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "headers/shaders.h"
#include "headers/textures.h"
#include "headers/renderer.h"

float timer = 0;
int main()
{
	Renderer<OpenGLCore> renderer; // instantiate our opengl renderer.

	ShaderLoader shaderLoader; // need a shader loader
	TextureLoader textureloader; // need a texture loader

	uint32_t windowWidth = 1280;
	uint32_t windowHeight = 720;
	float screenAR = (float)windowWidth / (float)windowHeight;

	glm::mat4 transform(1.0f);

		renderer.setUp(windowWidth, windowHeight, "this");

		textureloader.loadAllTextures("bin/textures");
		textureloader.loadTexturesToAtlas("bin/textures/Atlas",512,512,4);
		Texture texture1 = textureloader.getTextureFromAtlas("rock_large");
		//Texture texture1 = textureloader.getTexture("rock_large");
		const uint32_t newTextureID1= texture1.getUID();

		float t[] = 
		{
			 -0.5f, -0.5f, 0.0f,
			 0.0f, 0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f
		};
		
		// first 3 floats are vertex position, next two are texture coord
		float sv[] = 
		{
			 -0.5f, -0.5f, 0.0f, texture1.getMinUV().x, texture1.getMaxUV().y,   // top right
			 -0.5f, 0.5f, 0.0f, texture1.getMinUV().x, texture1.getMinUV().y,   // bottom right
			 0.5f,  0.5f, 0.0f, texture1.getMaxUV().x, texture1.getMinUV().y,   // bottom left
			 0.5f, -0.5f, 0.0f, texture1.getMaxUV().x, texture1.getMaxUV().y,    // top left 
		};
		
		uint32_t v;
		glGenBuffers(1, &v);
		glBindBuffer(GL_ARRAY_BUFFER, v);
		glBufferData(GL_ARRAY_BUFFER, sizeof(sv) , sv, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)0 ); //vertices
		glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 5, (void*)(3 * sizeof(float))); //Texture Coordinates
		glEnableVertexAttribArray(0); 
		glEnableVertexAttribArray(1);
		glViewport(0, 0,  windowWidth,windowHeight);
		float x = 0;
		shaderLoader.loadAllShaders("bin/shaders");
		Shader unlitShader = shaderLoader.getShader("unlitTexturedMesh");

		glMatrixMode(GL_MODELVIEW);
		bool windowShouldClose = false;
		while(!windowShouldClose)
		{
			renderer.startRender(windowShouldClose);
			glm::mat4 model = glm::mat4(1.0f); // Identity matrix
			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, newTextureID1);
			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_2D, newTextureID1);
			glUseProgram(unlitShader.getUID());
			unlitShader.setAlbedo(0);
			unlitShader.setNormalMap(1);
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			//transform[0] [3] -= .001f;
			transform[1][1] = screenAR;
			unlitShader.setMVP(transform);

			//glDrawArrays(GL_TRIANGLES, 0 , 3);
			glDrawArrays(GL_QUADS, 0 , 4);
			renderer.endRender();
			timer += 0.05f;
		}
}