#pragma once

 // --- Standard C++ Libraries ---
#include <memory>
#include <vector>
#include <string>
#include <string_view>
#include <optional>
#include <type_traits>

// --- CommonLibVR / F4SE ---
#include "RE/Fallout.h"
#include "REL/Relocation.h"
#include "F4SE/F4SE.h"

// --- Third-Party Dependencies (vcpkg) ---
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <fmt/format.h>
#include <xbyak/xbyak.h>

// --- Namespaces & Aliases ---

namespace logger = F4SE::log;

namespace stl
{
	using namespace F4SE::stl;

	template <class T>
	void write_thunk_call(std::uintptr_t a_src)
	{
		F4SE::AllocTrampoline(14);

		auto& trampoline = F4SE::GetTrampoline();
		T::func = trampoline.write_call<5>(a_src, T::thunk);
	}

	template <class F, size_t index, class T>
	void write_vfunc()
	{
		REL::Relocation<std::uintptr_t> vtbl{ F::VTABLE[index] };
		T::func = vtbl.write_vfunc(T::idx, T::thunk);
	}

	template <class F, class T>
	void write_vfunc()
	{
		write_vfunc<F, 0, T>();
	}
}


using namespace std::literals;

#define DLLEXPORT __declspec(dllexport)

#define VALIDATE_PTR(ptr)                                                                    \
    if (!ptr) {                                                                              \
        logger::error("{}:{} - Invalid pointer: {}", __FILE__, __LINE__, #ptr); \
        return;                                                                              \
    }