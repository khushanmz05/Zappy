#pragma once

#include <array>
#include <string>

const std::array<std::string, 7> &resourceNames();
int maxIncantationLevel();
int requiredResourceAmountForLevel(int level, const std::string &resource);
int requiredPlayerCountForLevel(int level);
