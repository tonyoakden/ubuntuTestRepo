#include "headers/shaders.h"


Shader::Shader() 
{
	std::cout << "Default constructor\n";
};

const GLuint Shader::getUID() const
{
	return shaderUID;
}

Shader::Shader(GLuint shaderUID) : shaderUID(shaderUID)
{
	mvp = glGetUniformLocation(shaderUID, "modelViewProjection");
	//std::cerr << "Uniform 'modelViewProjection " << mvp << std::endl;
	albedo = glGetUniformLocation(shaderUID, "albedo"); //if albedo is not found it will be set to -1
	normalMap = glGetUniformLocation(shaderUID, "normalMap"); //if albedo is not found it will be set to -1

}

void Shader::setMVP(const glm::mat4& transform) const
{
	const GLfloat* matrixData = glm::value_ptr(transform); 
	glUniformMatrix4fv( mvp, // Location of the uniform
	1,              // Number of matrices to upload (1 for a single matrix)
	GL_FALSE,       // Transpose? GL_FALSE for column-major (default in GLM/OpenGL)
	matrixData     // Pointer to the first element of the matrix data
	);
}

void Shader::setAlbedo(const GLuint textureUID) const
{
	glUniform1i(albedo, textureUID);
}

void Shader::setNormalMap(const GLuint normalMapUID) const
{
	glUniform1i(normalMap, normalMapUID);
}
GLuint ShaderLoader::compileShader(const std::string& source, GLenum type, GLint& success) {
	GLuint shader = glCreateShader(type);
	const GLchar* src = source.c_str();
	glShaderSource(shader, 1, &src, NULL);
	glCompileShader(shader);

	// Error checking
  //  GLint success;
	GLchar infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cerr << "ERROR::SHADER::COMPILATION_FAILED of type " << type << "\n" << infoLog << std::endl;
	}
	return shader;
}

GLuint ShaderLoader::createProgram(GLuint vertexShader, GLuint fragmentShader,	GLint& success) {
	GLuint program = glCreateProgram();
	glAttachShader(program, vertexShader);
	glAttachShader(program, fragmentShader);
	glLinkProgram(program);
	success = GL_FALSE;
	// Error checking
	GLchar infoLog[512];
	glGetProgramiv(program, GL_LINK_STATUS, &success); //success seems to always be true even when linking fails!
	if (!success) {
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		std::cerr << "ERROR::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
	}

	// Delete the shaders as they're linked into our program now and no longer necessary
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	return program;
}

// Loads our custom shader file and splits it into vertex and fragment, compiles and links them
//Assumes following order: Fragment, Vertex.  Sections split like this <FRAGMENT>
GLuint ShaderLoader::createShader(const char* filename,	GLint& success) 
{
	std::string line;
	std::ifstream myReadFile(filename);
	if (!myReadFile.is_open()) 
	{
		std::cerr << "ERROR::SHADER::FILE_NOT OPENED: " << filename << std::endl;
		return 0;
	}
	std::stringstream vertexBuffer;
	std::stringstream fragmentBuffer;
	std::getline(myReadFile, line);
	while (!myReadFile.eof() && line != "<FRAGMENT>") 
	{
		vertexBuffer << line<< std::endl;
		std::getline(myReadFile, line);
	}
	std::getline(myReadFile, line);
	while (!myReadFile.eof() ) 
	{
		fragmentBuffer << line << std::endl;
		std::getline(myReadFile, line);
	}
	GLuint  program;
	myReadFile.close();
	std::cout << "Compiling Vertex\n";
	GLuint vertex = compileShader(vertexBuffer.str(),GL_VERTEX_SHADER,success);
	if(!success)
	{
		return program;
	}
	std::cout << "Compiling Fragment\n";
	GLuint fragment  = compileShader(fragmentBuffer.str(),GL_FRAGMENT_SHADER, success);
	if(!success)
	{
		return program;
	}
	std::cout << "Linking\n";
	program =  createProgram(vertex, fragment, success);	
	return program;
}
namespace fs = std::filesystem;
void ShaderLoader::loadAllShaders(const std::string& path)
{
	// Iterate over all entries (files and subdirectories) in the specified directory
	for (const auto& entry : fs::directory_iterator(path)) {
		// entry.path() returns a std::filesystem::path object
		if(entry.path().extension() == ".ss")
		{
			std::cout << entry.path().filename() << std::endl; 
			GLint success = false;
			GLuint shaderUID = createShader(entry.path().c_str(), success) ;
			if(success)
			{
				Shader newShader(shaderUID);
				// Usign .emplace prevents default constructor being called
				shaderMap.emplace(std::make_pair(entry.path().stem().string() ,  newShader));
			}
		}
	}
}

const GLuint ShaderLoader::getShaderUID(const std::string& shaderName)
{
	return shaderMap[shaderName].getUID();
}

const Shader& ShaderLoader::getShader(const std::string& shaderName)
{
	return shaderMap[shaderName];
}