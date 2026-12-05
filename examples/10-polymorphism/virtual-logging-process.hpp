#pragma once
#include "logger.hpp"

inline void process(const Logger& logger) {
    logger.log("started");
    logger.log("finished");
    logger.flush();
}
