#pragma once

/*
#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#undef cdecl // Workaround for Clang 14 CMake configure error.

#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/msvc_sink.h>
#include <fmt/format.h>

#include <latch>
*/

#include <RE/Skyrim.h>
#include <SKSE/SKSE.h>
#include <SimpleIni.h>
//#include <SKSEMenuFramework.h>
#include <spdlog/pattern_formatter.h>
//#ifndef _Windows_
//	#define _Windows_
//#endif
//#include "FrontierAPI.h"
#include <latch>
#include <gsl/util>


using namespace std::string_view_literals;

/*
template <>
struct fmt::formatter<RE::BSFixedString>
{
	// Presentation format: 'f' - fixed, 'e' - exponential.
	char presentation = 'f';

	// Parses format specifications of the form ['f' | 'e'].
	constexpr auto parse(format_parse_context& ctx) -> format_parse_context::iterator
	{
		auto it = ctx.begin(), end = ctx.end();
		if (it != end && (*it == 'f'))
			presentation = *it++;

		// Check if reached the end of the range:
		if (it != end && *it != '}')
			throw_format_error("invalid format");

		// Return an iterator past the end of the parsed range:
		return it;
	}
	// Formats the point p using the parsed format specification (presentation)
	// stored in this formatter.
	auto format(const RE::BSFixedString& v, format_context& ctx) const -> format_context::iterator
	{
		// ctx.out() is an output iterator to write to.
		return fmt::format_to(ctx.out(), "{}", v.data());
	}
};
*/

// Compatible declarations with other sample projects.
#define DLLEXPORT __declspec(dllexport)

using namespace std::literals;
using namespace REL::literals;

//namespace logger = SKSE::log;


// Set on fatal errors, e.g. if I can't load my Forms from the .esp
//inline bool ModDisabled = false;

//inline FrontierAPI::IFrontier1* Frontier1 = nullptr;

#define MAKE_DEFAULT_LOGGER(a_func, a_level_val)                                              \
                                                                                      \
	template <class... Args>                                                          \
	struct [[maybe_unused]] a_func                                                    \
	{                                                                                 \
		a_func() = delete;                                                            \
                                                                                      \
		explicit a_func(                                                              \
			/*spdlog::level::level_enum a_level,*/                                    \
			fmt::format_string<Args...> a_fmt,                                        \
			Args&&... a_args,                                                         \
			std::source_location a_loc = std::source_location::current()) \
		{                                                                             \
			auto logger = spdlog::default_logger();                                   \
			if (logger && logger->should_log(a_level_val)) {                          \
				spdlog::log(                                                          \
					spdlog::source_loc{                                               \
						a_loc.file_name(),                                            \
						static_cast<int>(a_loc.line()),                               \
						a_loc.function_name() },                                      \
					a_level_val,                                                      \
					a_fmt,                                                            \
					std::forward<Args>(a_args)...);                                   \
			}                                                                         \
		}                                                                             \
	};                                                                                \
                                                                                      \
	template <class... Args>                                                          \
	a_func(fmt::format_string<Args...>, Args&&...) -> a_func<Args...>;

namespace logger
{
	MAKE_DEFAULT_LOGGER(info, spdlog::level::info);
	MAKE_DEFAULT_LOGGER(error, spdlog::level::err);
	MAKE_DEFAULT_LOGGER(debug, spdlog::level::debug);
	MAKE_DEFAULT_LOGGER(trace, spdlog::level::trace);
	MAKE_DEFAULT_LOGGER(warn, spdlog::level::warn);
	MAKE_DEFAULT_LOGGER(critical, spdlog::level::critical);
}


//namespace util {
//    using SKSE::stl::report_and_fail;
//}

[[noreturn]] inline void raise_exception(
	const char* expressionText,
	const std::source_location& loc = std::source_location::current()) // Holt die Position des Aufrufers [2]
{
	// 1. Wir bauen eine extrem detaillierte Fehlermeldung
	std::string crashMeldung = std::format(
		"Assertion failed: ({}) in File: {}:{} ({})",
		expressionText,
		loc.file_name(),
		loc.line(),
		loc.function_name()
	);

	// 2. Unbedingt ins eigene Plugin-Log spiegeln
	logger::critical("{}", crashMeldung);

	// 3. Übergabe an Windows SEH für den Crash Logger SSE
	// Wir kopieren den String in den Heap, damit der Zeiger im Dump garantiert gültig bleibt
	char* permanentMessage = _strdup(crashMeldung.c_str());

	ULONG_PTR args[2];
	args[0] = 0xDEADC0DE;                          // Unser Plugin-Marker
	args[1] = reinterpret_cast<ULONG_PTR>(permanentMessage); // Die detaillierte Nachricht

	RaiseException(
		0xE0000001,
		EXCEPTION_NONCONTINUABLE,
		2,
		args
	);
}

// Das Makro, das die Condition prüft und lesbar macht
#define release_assert(expression) \
    do { \
        if (!(expression)) { \
            raise_exception(#expression); \
        } \
    } while (0)

namespace logger
{
	template <class... Args>
	struct [[maybe_unused]] fatal
	{
		fatal() = delete;

		[[noreturn]] explicit fatal(
			fmt::format_string<Args...> a_fmt,
			Args&&... a_args,
			std::source_location a_loc = std::source_location::current())
		{
			auto message = fmt::format(a_fmt, std::forward<Args>(a_args)...);
			raise_exception(message.c_str(), a_loc);
		}
	};

	template <class... Args>
	fatal(fmt::format_string<Args...>, Args&&...) -> fatal<Args...>;
}

namespace slavetats_ng
{
	typedef bool fail_t;
}

template <typename T>
class singleton {
public:
	static T& get_instance() {
		static T instance;
		return instance;
	}

	// Kopieren und Zuweisen strikt verbieten
	singleton(const singleton&) = delete;
	singleton& operator=(const singleton&) = delete;
	singleton(singleton&&) = delete;
	singleton& operator=(singleton&&) = delete;

protected:
	singleton() = default;
	virtual ~singleton() = default;
};
