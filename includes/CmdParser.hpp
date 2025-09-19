// Copyright (C) 2025 Mihajlo Ilic and KrowlerTest contributors

#ifndef CMD_PARSER_HPP
#define CMD_PARSER_HPP

#include <string>
#include <vector>

namespace ktest
{
    namespace hidden
    {
        class CmdParser
        {
            public:
                CmdParser() = default;

                void parse(int argc, char** argv);

                std::string filter() const;
                std::string logLevel() const;
                
                bool hasShuffle() const;
                bool isRunner() const;
                bool isUnorderedLogging() const;

                unsigned runnerIndex() const;
                unsigned runnerLastTest() const;

                unsigned shuffleSeed() const;
                unsigned numRunners() const;

            private:
                std::string _filter;
                std::string _logLevel;

                bool _hasShuffle;
                bool _isRunner;
                bool _isUnorderedLogging;

                unsigned _runnerIndex;
                unsigned _runnerLastTest;

                unsigned _shuffleSeed;
                unsigned _numRunners;

                std::vector<std::string> _outputFiles;
        };
    }
}

#endif