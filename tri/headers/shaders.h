#pragma once
#include <glad/glad.h>
#include<GLFW/glfw3.h>
#include<iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>
#include <map>
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

class Shader
{
private:
		GLuint shaderUID;
		GLint mvp;
		GLint albedo;
		GLint normalMap;
public:
	Shader(GLuint shaderUID);
	Shader(); // we need default constructor for map but it's never called
	const GLuint getUID() const;
	void setMVP(const glm::mat4& transform) const;
	void setAlbedo(const GLuint albedo) const;
	void setNormalMap(const GLuint normalMap) const;
};

class ShaderLoader
{
private:
	GLuint compileShader(const std::string& source, GLenum type, GLint& success);
	GLuint createProgram(GLuint vertexShader, GLuint fragmentShader,	GLint& success);
	std::map<std::string, Shader> shaderMap; //change this so it maps name to a shader object which contains the UID
public:
	GLuint createShader(const char* filename,	GLint& success) ;
	void loadAllShaders(const std::string& path);
	const GLuint getShaderUID(const std::string& shader);
	const Shader& getShader(const std::string& shader);
};