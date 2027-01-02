#pragma once

#include "Model.h"

namespace ve {
	class AssetManager
	{
	private:
		static std::unordered_map<std::string, Model> s_models;
	};
}

