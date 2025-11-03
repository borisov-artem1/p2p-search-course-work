#pragma once
#include <iostream>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/sinks/rotating_file_sink.h>

#include "ConfigParse.h"
#include "../serialization/json.hpp"


namespace p2p
{
    class Logger
    {
    public:
        static void init(const PLogConfig& config)
        {
            try
            {
                std::vector<spdlog::sink_ptr> sinks;

                if (config.enable_console_log)
                {
                    const auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
                    sinks.push_back(console_sink);
                } else
                {
                    const auto file_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(
                        config.log_file
                        , config.max_log_size
                        , config.max_log_files
                        );
                    sinks.push_back(file_sink);
                }

                auto logger = std::make_shared<spdlog::logger>("p2p_logger", sinks.begin(), sinks.end());

                if (config.show_timestamp && config.show_log_level)
                    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] [%^%l%$] %v");
                else if (config.show_timestamp)
                    logger->set_pattern("[%Y-%m-%d %H:%M:%S.%e] %v");
                else if (config.show_log_level)
                    logger->set_pattern("[%^%l%$] %v");
                else
                    logger->set_pattern("%v");

                if (!config.validate())
                {
                    throw std::runtime_error("Invalid logging configuration");
                }

                if (config.log_level == "DEBUG")
                {
                    spdlog::set_level(spdlog::level::debug);
                } else if (config.log_level == "INFO")
                {
                    spdlog::set_level(spdlog::level::info);
                } else if (config.log_level == "WARN")
                {
                    spdlog::set_level(spdlog::level::warn);
                } else if (config.log_level == "ERROR")
                {
                    spdlog::set_level(spdlog::level::err);
                }
                set_default_logger(logger);
                spdlog::flush_on(spdlog::level::info);
            } catch (const std::exception& ex)
            {
                auto console = spdlog::stdout_color_mt("fallback");
                set_default_logger(console);
                spdlog::error(ex.what());
            }
        }

    };

}