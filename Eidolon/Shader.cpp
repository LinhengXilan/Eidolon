/**
 * @file Shader.cpp
 * @author LinhengXilan
 * @version 0.0.0.9
 * @date 2026-11-30
 */

#include <Pch.h>
#include <Shader.h>
#include <Logger.h>

namespace
{
	HMODULE sDxcModule = nullptr;
	ms::ComPtr<IDxcUtils> sUtils;
	ms::ComPtr<IDxcCompiler3> sCompiler;
}

bool ShaderCompiler::Initialize()
{
	sDxcModule = LoadLibraryW(L"dxcompiler.dll");
	if (!sDxcModule)
	{
		Logger::Log(L"[Shader] 找不到 dxcompiler.dll。");
		return false;
	}
	auto createInstance = reinterpret_cast<DxcCreateInstanceProc>(GetProcAddress(sDxcModule, "DxcCreateInstance"));
	if (!createInstance)
	{
		Logger::Log(L"[Shader] dxcompiler.dll 中找不到 DxcCreateInstance");
		return false;
	}
	HRESULT hr = createInstance(CLSID_DxcUtils, IID_PPV_ARGS(&sUtils));
	if (FAILED(hr))
	{
		Logger::LogHresult(L"Shader", L"DxcUtils", hr);
		return false;
	}

	hr = createInstance(CLSID_DxcCompiler, IID_PPV_ARGS(&sCompiler));
	if (FAILED(hr))
	{
		Logger::LogHresult(L"Shader", L"DxcCompiler", hr);
		return false;
	}

	Logger::Log(L"[Shader] DXC 已就绪");
	return true;
}

void ShaderCompiler::Shutdown()
{
	sCompiler.Reset();
	sUtils.Reset();
	if (sDxcModule)
	{
		FreeLibrary(sDxcModule);
		sDxcModule = nullptr;
	}
}

bool ShaderCompiler::Compile(const wchar* path, const wchar* entryPoint, const wchar* targetProfile, ms::ComPtr<IDxcBlob>& outBytecode)
{
	ms::ComPtr<IDxcBlobEncoding> source;
	UINT32 codepage = CP_UTF8;
	HRESULT hr = sUtils->LoadFile(path, &codepage, &source);
	if (FAILED(hr))
	{
		Logger::Log(L"[Shader] 读取失败: %s", path);
		return false;
	}

	DxcBuffer buffer{};
	buffer.Ptr = source->GetBufferPointer();
	buffer.Size = source->GetBufferSize();
	buffer.Encoding = DXC_CP_UTF8;

	const wchar* args[] =
	{
		path,
		L"-E", entryPoint,
		L"-T", targetProfile,
		L"-Zi", L"-Qembed_debug",
		L"-O3",
	};

	ms::ComPtr<IDxcResult> result;
	hr = sCompiler->Compile(&buffer, args, _countof(args), nullptr, IID_PPV_ARGS(&result));
	if (FAILED(hr))
	{
		Logger::LogHresult(L"Shader", L"Compile", hr);
		return false;
	}

	HRESULT compilerStatus = E_FAIL;
	hr = result->GetStatus(&compilerStatus);
	if (FAILED(hr) || FAILED(compilerStatus))
	{
		ms::ComPtr<IDxcBlobUtf8> errors;
		result->GetOutput(DXC_OUT_ERRORS, IID_PPV_ARGS(&errors), nullptr);
		if (errors && errors->GetStringLength() > 0)
		{
			Logger::Log(L"[Shader] 编译错误:\n%hs", errors->GetStringPointer());
		}
		return false;
	}

	hr = result->GetOutput(DXC_OUT_OBJECT, IID_PPV_ARGS(&outBytecode), nullptr);
	if (FAILED(hr) || !outBytecode)
	{
		Logger::Log(L"[Shader] 获取字节码失败");
		return false;
	}

	Logger::Log(L"[Shader] 编译成功: %s (%s %s)，%llu 字节", path, entryPoint, targetProfile, outBytecode->GetBufferSize());
	return true;
}
