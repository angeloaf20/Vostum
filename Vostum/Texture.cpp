#include "stdafx.h"
#include "Texture.h"
#include "Game.h"

namespace ve {
	Texture2D::Texture2D(const std::filesystem::path &path, bool isAlpha):
		m_isAlpha{ isAlpha }
	{
		int nrChannels;
		std::string pathStr = path.string();
		uint8_t* bytes = stbi_load(pathStr.c_str(), &m_width, &m_height, &nrChannels, 0);
		if (!bytes)
		{
			throw new std::runtime_error(std::format("stbi_load failed for path: {}", pathStr));
		}

		std::println("{}, {}, {}\n", m_width, m_height, nrChannels);

		m_d3dTexture = Game::Get().GetRenderer().CreateTexture2D(bytes, m_width, m_height, nrChannels);
	}
}
