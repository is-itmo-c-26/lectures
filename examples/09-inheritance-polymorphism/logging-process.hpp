#pragma once
#include "abstract-logger.hpp"

inline void process(ILogger& logger) {
    logger.log("started");
    logger.log("finished");
}
