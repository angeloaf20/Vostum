#pragma once

namespace ve {
	class Texture2D
	{
	public:
		Texture2D(const std::filesystem::path& path, bool isAlpha = false);

	private:
		ComPtr<ID3D11Texture2D> m_d3dTexture;
		int m_width, m_height;
		bool m_isAlpha;
	};
}

