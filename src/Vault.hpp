#pragma once

#include <string>
#include <filesystem>

class Vault {
public:
    static void init();
    static std::filesystem::path getVaultPath();
private:
    static std::string key;
    static std::filesystem::path vaultPath;
};
