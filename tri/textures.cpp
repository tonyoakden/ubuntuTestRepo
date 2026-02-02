#include "headers/textures.h"

#define STB_IMAGE_IMPLEMENTATION

#include <stb/stb_image.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb/stb_image_write.h>
#include <vector>
#include <algorithm>

//test edit
Texture::Texture() 
{
	std::cout << "Default constructor\n";
};

Texture::Texture(GLuint textureUID) : textureUID(textureUID)
{
    // By default this texture occupies the whole sheet 
    // For texture atlassing these values will be different
    minUV = {0,0};
    maxUV = {1,1};
}

Texture::Texture(GLuint textureUID, const glm::vec2 minUV, const glm::vec2 maxUV) : textureUID(textureUID), minUV(minUV), maxUV(maxUV)
{
    // By default this texture occupies the whole sheet 
    // For texture atlassing these values will be different
}


// A simple texture loading function.  
uint32_t TextureLoader::loadTexture(const char* path) {
    unsigned int textureID;
    glGenTextures(1, &textureID);
    
    // Use a library like stb_image to load image data from 'path'
    int width, height, nrChannels;
    unsigned char *data = stbi_load(path, &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format = GL_RGB;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        // Set the texture wrapping/filtering options (modify as needed)
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }
    else
    {
        std::cout << "Failed to load texture" << std::endl;
    }
    stbi_image_free(data); // Free the image memory
    return textureID;
}

namespace fs = std::filesystem;
void TextureLoader::loadAllTextures( const std::string& path)
{
	// Iterate over all entries (files and subdirectories) in the specified directory
	for (const auto& entry : fs::directory_iterator(path)) {
		// entry.path() returns a std::filesystem::path object
		uint32_t newTextureID = loadTexture(entry.path().c_str()); 
		if(newTextureID != -1)
		{
				Texture newTexture(newTextureID);
			//	std::cout<< "Adding Texture: " << entry.path().stem().string() <<", " << newTextureID<<std::endl;
				// Using .emplace prevents default constructor being called
				textureMap.emplace(std::make_pair(entry.path().stem().string() , newTexture));
		}

	}
}

class workingStruct
{
    public:
    std::string path;
    std::string name;
    int pixelWidth;
    int pixelHeight;

    bool operator < (const workingStruct& r) 
    {
        // Uses std::tie for lexicographical comparison of members
        return pixelHeight > r.pixelHeight ;
    }
};

bool sortFunction(workingStruct w1, workingStruct w2)
{
    return w1.pixelHeight > w2.pixelHeight;
}
void TextureLoader::loadTexturesToAtlas(const std::string& path, const uint32_t atlasWidth,const uint32_t atlasHeight, const uint32_t atlasChannels)
{



    // Create the texture atlas
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glm::vec2 imageStart = {0,0}; // where the next image starts in the atlas
    GLenum format = GL_RGB;
    if (atlasChannels == 1)
        format = GL_RED;
    else if (atlasChannels == 3)
        format = GL_RGB;
    else if (atlasChannels == 4)
        format = GL_RGBA;





    //create buffer
   unsigned char pixels[atlasWidth * atlasHeight * atlasChannels];
  // unsigned char* pixels = new unsigned char[atlasWidth * atlasHeight * atlasChannels];
    // 1. Fill pixels with color data (e.g., create a pattern)
    unsigned char* targetPointer = pixels;
    for (int y = 0; y < atlasHeight; y++) 
    {
        for (int x = 0; x < atlasWidth; x++) 
        {
            for (int c = 0; c < atlasChannels; c++) 
            {
                *targetPointer++  = 0;
            }
        }
    }

    
    std::vector<workingStruct> fileList;
    for (const auto& entry : fs::directory_iterator(path)) 
    {
        int imageWidth, imageHeight, nrChannels;
        stbi_info(entry.path().c_str(), &imageWidth, &imageHeight, &nrChannels);
        workingStruct working = {entry.path().string(),entry.path().stem().string(), imageWidth, imageHeight};
        fileList.push_back(working);
    }
    std::sort(fileList.begin(),fileList.end());
    //return 0;
    for(const auto& thisEntry: fileList)
    {
        std::cout << thisEntry.path << std::endl;
    }

    //for (const auto& entry : fs::directory_iterator(path)) 
    float currentRowHeight = -1;
    for (const auto& entry : fileList) 
    {
        
        int imageWidth, imageHeight, nrChannels;
        unsigned char *data = stbi_load(entry.path.c_str(), &imageWidth, &imageHeight, &nrChannels, 0);
        //    std::cout << "atlassing processing: " << entry.path() << ", " << imageWidth << ", " << imageHeight << std::endl;
        if (data)
        {
            GLenum format = GL_RGB;
            if (nrChannels == 1)
                format = GL_RED;
            else if (nrChannels == 3)
                format = GL_RGB;
            else if (nrChannels == 4)
                format = GL_RGBA;
        }
        if(nrChannels >= 3)
        {
            float pixelsRemaining = atlasWidth - imageStart.x;
            if(imageWidth > pixelsRemaining)
            {
                imageStart.x = 0;
                imageStart.y += currentRowHeight + 1;
                currentRowHeight = -1;
            }

            if(currentRowHeight == -1) currentRowHeight = imageHeight;
            unsigned char* dest = pixels + atlasChannels * ((int)imageStart.x + ((int)imageStart.y * atlasWidth));
            unsigned char* source = data;         
            for (int y = 0; y < imageHeight; y++) 
            {
                for (int x = 0; x < imageWidth; x++) 
                {

                    for(int i=0;i < nrChannels; i++)
                    {
                        *dest++ = *source++;
                    }
                    if(nrChannels == 3 && atlasChannels == 4)
                    {
                        *dest++ = 255;
                    }
                }

                dest += (atlasWidth - imageWidth) * atlasChannels; // skip rest of line
            }
            glm::vec2 minUV = {imageStart.x /(float)atlasWidth, imageStart.y/(float)atlasHeight};
            glm::vec2 maxUV = minUV + glm::vec2( imageWidth/(float)atlasWidth, imageHeight/(float)atlasHeight );
            Texture newTexture(textureID, minUV, maxUV);
            textureAtlasMap.emplace(std::make_pair(entry.name, newTexture));
            imageStart.x += imageWidth + (1 * atlasChannels); // +atlasChannelscreates a buffer of 2 pixels between sprites to prevent bleeding
        }
      //  else
       // {
       //     std::cout << "atlassing only supports 4 channel source textures at the moment \n";
       // }

    }

    // 2. Write the image
    stbi_write_png("textAtlasImage.png", atlasWidth, atlasHeight, atlasChannels, pixels, atlasWidth * atlasChannels);

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, format, atlasWidth, atlasHeight, 0, format, GL_UNSIGNED_BYTE, pixels);
    glGenerateMipmap(GL_TEXTURE_2D);

    // Set the texture wrapping/filtering options (modify as needed)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  //  delete[] pixels;

}


const Texture& TextureLoader::getTexture(const std::string& textureName)
{
        return textureMap[textureName];
}

const Texture& TextureLoader::getTextureFromAtlas(const std::string& textureName)
{
        return textureAtlasMap[textureName];
}