#pragma once

#include "Mesh.h"

namespace ve {
	class Model
	{
	public:
		// models and other resources should ideally be loaded in from binary data
		Model(const std::filesystem::path& path);

		void Draw();

	private:
		void ProcessNode(aiNode* node, const aiScene* scene);
		Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
		std::vector<Mesh> m_meshes;
	};
}

