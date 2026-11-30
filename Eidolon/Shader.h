/**
 * @file Shader.h
 * @author LinhengXilan
 * @version 0.0.0.9
 * @date 2026-11-30
 */

#ifndef SHADER_H
#define SHADER_H

#include <Types.h>
#include <wrl/client.h>
#include <dxcapi.h>

namespace ms = Microsoft::WRL;

class ShaderCompiler
{
public:
	static bool Initialize();
	static void Shutdown();
	static bool Compile(const wchar* path, const wchar* entryPoint, const wchar* targetProfile, ms::ComPtr<IDxcBlob>& outBytecode);
};

#endif