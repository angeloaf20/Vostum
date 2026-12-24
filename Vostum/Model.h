#pragma once

#include "Mesh.h"

namespace ve {
	class Model
	{
	public:
		// models and other resources should ideally be loaded in from binary data
		Model(const std::filesystem::path& path);

	private:
		bool Load();

		std::vector<Mesh> meshes;
	};
}

