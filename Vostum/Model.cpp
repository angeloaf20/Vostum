#include "stdafx.h"
#include "Model.h"
#include "Vertex.h"

namespace ve {
	Model::Model(const std::filesystem::path& path)
	{
		Assimp::Importer importer;
		
		const aiScene* scene = importer.ReadFile(path.string(), aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

		if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
		{
			throw new std::runtime_error(std::format("Assimp::Importer::ReadFile failed: {}", importer.GetErrorString()));
		}

		ProcessNode(scene->mRootNode, scene);
	}

	void Model::ProcessNode(aiNode * node, const aiScene * scene)
	{
		for (uint32_t i = 0; i < node->mNumMeshes; i++)
		{
			aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
			m_meshes.emplace_back(ProcessMesh(mesh, scene));
		}

		for (uint32_t i = 0; i < node->mNumChildren; i++)
		{
			ProcessNode(node->mChildren[i], scene);
		}
	}

	Mesh Model::ProcessMesh(aiMesh * mesh, const aiScene * scene)
	{
		std::vector<Vertex> vertices{};
		std::vector<uint32_t> indices{};

		for (uint32_t v = 0; v < mesh->mNumVertices; v++)
		{
			Vertex vertex;

			if (mesh->HasPositions())
			{
				vertex.Position = float3{ mesh->mVertices[v].x, mesh->mVertices[v].y, mesh->mVertices[v].z };
			}

			if (mesh->HasNormals())
			{
				vertex.Normal = float3{ mesh->mNormals[v].x, mesh->mNormals[v].y, mesh->mNormals[v].z };
			}
			else
			{
				vertex.Normal = float3{ 0.0f, 0.0f, 0.0f };
			}

			if (mesh->mTextureCoords[0])
			{
				vertex.TexCoord = float2{ mesh->mTextureCoords[0][v].x, mesh->mTextureCoords[0][v].y };
			}
			else
			{
				vertex.TexCoord = float2{ 0.0f, 0.0f };
			}

			vertices.emplace_back(vertex);
		}

		for (uint32_t f = 0; f < mesh->mNumFaces; f++)
		{
			aiFace face = mesh->mFaces[f];
			for (uint32_t i = 0; i < face.mNumIndices; i++)
			{
				indices.emplace_back(face.mIndices[i]);
			}
		}

		return Mesh{ vertices, indices };
	}

	void Model::Draw()
	{
		for (auto& mesh : m_meshes)
		{
			mesh.Draw();
		}
	}
}
