// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#include "../includes/CmdParser.hpp"

#include <cstring>
#include <cstdlib>
#include <iostream>
#include <regex>
#include <unordered_map>

namespace ktest
{
    namespace hidden
    {
        enum CmdArgumentValue
        {
            ARG_FILTER,
            ARG_LOG_LEVEL,
            ARG_SHUFFLE,
            ARG_RUNNER,
            ARG_NUM_RUNNERS,
            ARG_UNORDERED_LOGGING,
            ARG_UNKNOWN
        };

        static const std::unordered_map<std::string, CmdArgumentValue> cmdArgumentMap = 
        {
            {"--filter",          ARG_FILTER},
            {"--log-level",       ARG_LOG_LEVEL},
            {"--shuffle",         ARG_SHUFFLE},
            {"--runner",          ARG_RUNNER},
            {"--num-runners",     ARG_NUM_RUNNERS},
            {"--unordered-logging", ARG_UNORDERED_LOGGING}
        };

        CmdArgumentValue parseCmdArgument(const std::string& str)
        {
            auto it = cmdArgumentMap.find(str);
            if (it != cmdArgumentMap.end())
            {
                return it->second;
            }
            return ARG_UNKNOWN;
        }

        bool validateLogLevel(const std::string& level)
        {
            return level == "silent" || level == "standard" || level == "verbose";
        }

        bool isValidFilter(const std::string& filter)
        {   
            try
            {
                std::regex filterRegex(filter);
            }
            catch (const std::regex_error& e)
            {
                return false;
            }

            return true;
        }

        void CmdParser::parse(int argc, char** argv)
        {
            _filter = "";
            _logLevel = "standard";

            _hasShuffle = false;
            _isRunner = false;
            _isUnorderedLogging = false;

            _runnerIndex = 0;
            _runnerLastTest = 0;

            _shuffleSeed = 0;
            _numRunners = 1;

            for (int i = 1; i < argc; ++i)
            {
                auto cmdArg = parseCmdArgument(argv[i]);
                switch (cmdArg)
                {
                    case ARG_FILTER:
                        if (i + 1 < argc)
                        {
                            _filter = argv[++i];
                        }
                        break;

                    case ARG_LOG_LEVEL:
                        if (i + 1 < argc)
                        {
                            _logLevel = argv[++i];
                        }
                        break;

                    case ARG_SHUFFLE:
                        _hasShuffle = true;
                        if (i + 1 < argc && std::isdigit(argv[i + 1][0]))
                        {
                            _shuffleSeed = std::strtoul(argv[++i], nullptr, 10);
                        }
                        else
                        {
                            _shuffleSeed = static_cast<unsigned>(std::time(nullptr));
                        }
                        break;

                    case ARG_RUNNER:
                        _isRunner = true;
                        if (i + 1 < argc && std::isdigit(argv[i + 1][0]))
                        {
                            _runnerIndex = std::strtoul(argv[++i], nullptr, 10);
                        }
                        else
                        {
                            _runnerIndex = 0; // Default to 0 if not specified
                        }

                        if (i + 1 < argc && std::isdigit(argv[i + 1][0]))
                        {
                            _runnerLastTest = std::strtoul(argv[++i], nullptr, 10);
                        }
                        else
                        {
                            _runnerLastTest = 0; // Default to 0 if not specified
                        }
                        break;

                    case ARG_UNORDERED_LOGGING:
                        _isUnorderedLogging = true;
                        break;

                    case ARG_NUM_RUNNERS:
                        if (i + 1 < argc)
                        {
                            _numRunners = std::strtoul(argv[++i], nullptr, 10);
                        }
                        break;

                    default:
                        std::cerr << "[ ERROR ] Unknown argument: " << argv[i] << ".\nUse --filter, --log-level, or --shuffle" << std::endl;
                        std::exit(EXIT_FAILURE);
                }
            }
        }

        std::string CmdParser::filter() const
        {
            return _filter;
        }

        std::string CmdParser::logLevel() const
        {
            return _logLevel;
        }

        bool CmdParser::hasShuffle() const
        {
            return _hasShuffle;
        }

        unsigned CmdParser::shuffleSeed() const
        {
            return _shuffleSeed;
        }

        bool CmdParser::isRunner() const
        {
            return _isRunner;
        }

        bool CmdParser::isUnorderedLogging() const
        {
            return _isUnorderedLogging;
        }

        unsigned CmdParser::runnerIndex() const
        {
            return _runnerIndex;
        }

        unsigned CmdParser::runnerLastTest() const
        {
            return _runnerLastTest;
        }

        unsigned CmdParser::numRunners() const
        {
            return _numRunners;
        }
    }
}