#pragma once
#include <sys/resource.h>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class OpenGLCore
{
private:
	GLFWwindow* w ;
public:
	OpenGLCore(){};
	void setUp(uint32_t windowWidth,uint32_t windowHeight, std::string name)
	{
		glfwInit();
		w = glfwCreateWindow(windowWidth, windowHeight, name.c_str(), NULL, NULL);
		glfwMakeContextCurrent(w);
		gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
	}
	void finishRender() 
	{
		glfwSwapBuffers(w);
		glfwPollEvents();
	}

	bool startRender()
	{
		if(glfwWindowShouldClose(w)) return true;
		glClear(GL_COLOR_BUFFER_BIT);
		return false;
	}
};

template <typename CoreEngine>
class Renderer
{
private:
	CoreEngine coreEngine;
public:
	Renderer(){};
	void setUp(uint32_t windowWidth,uint32_t windowHeight, std::string name)
	{
		coreEngine.setUp(windowWidth,windowHeight, name);
	}

	void startRender(bool& closeWindow)
	{
		closeWindow = coreEngine.startRender();
	}

	void endRender() 
	{
		coreEngine.finishRender();
	}
};