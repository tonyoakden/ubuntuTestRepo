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

class Texture
{
	private:
		GLuint textureUID;
		glm::vec2 minUV;
		glm::vec2 maxUV;
	public:
	Texture(GLuint textureUID);
	Texture(GLuint textureUID, const glm::vec2 minUV, const glm::vec2 maxUV);
	Texture(); // we need default constructor for map but it's never called
	const GLuint getUID() const {return textureUID;} ;
	const glm::vec2 getMinUV() const {return minUV;} ;
	const glm::vec2 getMaxUV() const {return maxUV;} ;
};

class TextureLoader
{
private:
	std::map<std::string, Texture> textureMap; //change this so it maps name to a shader object which contains the UID
		std::map<std::string, Texture> textureAtlasMap; //change this so it maps name to a shader object which contains the UID
public:
	void loadAllTextures(const std::string& path);
	void loadTexturesToAtlas( const std::string& path, const uint32_t width, const uint32_t height, const uint32_t channels);
	uint32_t loadTexture(const char* path); 
	const Texture& getTexture(const std::string& textureName);
	const Texture& getTextureFromAtlas(const std::string& textureName);
};