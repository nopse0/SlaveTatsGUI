#pragma once

namespace slavetats_ui
{
	namespace config
	{
		struct ConfigData
		{
			std::string logLevel = "info";
			std::string logFlushLevel = "info";
			std::string logPatternFormat = "[%T.%f] [%=5t] [%n] [%L] [%s:%#] %v";
			std::map<std::string, std::string> logLevels;
		};

		class Config : public singleton<Config>
		{
		public:
			ConfigData  data;
		};

	}
}
