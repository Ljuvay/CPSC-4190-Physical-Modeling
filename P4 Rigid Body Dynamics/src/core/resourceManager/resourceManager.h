#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include "glm/glm.hpp"

#include <vector>
#include <unordered_map>
#include <memory>

#include "mesh.h"
#include "shader.h"

class ResourceManager {
public:
	void addMesh(const std::string& meshPath, const std::string& meshName);
	void deleteMesh(const std::string& meshName);
	void updateMesh(const std::string& meshName, Mesh newMesh);

	void addShader(const std::string& shaderPath_vs, const std::string& shaderPath_fs, const std::string& shaderName);
	void deleteShader(const std::string& shaderName);

	bool hasMesh(const std::string& meshName);
	bool hasShader(const std::string& meshName);

	Shader& getShaderData(const std::string& shaderName);
	Mesh& getMeshData(const std::string& meshName);
private:
	std::unordered_map<std::string, Mesh> meshContainer;
	std::unordered_map<std::string, std::unique_ptr<Shader>> shaderContainer;
};


#endif // !RESOURCEMANAGER_H

//std::unordered_map<std::string, std::unique_ptr<Shader>> _Shaders;
//_Shaders.emplace("boundingBoxShader", std::make_unique<Shader>("resources/shaders/boundingBox_vs.glsl", "resources/shaders/boundingBox_fs.glsl"));
//_Shaders.emplace("SPHParticleShader", std::make_unique<Shader>("resources/shaders/SPHParticle_vs.glsl", "resources/shaders/SPHParticle_fs.glsl"));
//_Shaders.emplace("defaultMeshShader", std::make_unique<Shader>("resources/shaders/defaultMesh_vs.glsl", "resources/shaders/defaultMesh_fs.glsl"));
