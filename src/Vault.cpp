#include <iostream>
#include <sys/stat.h>

#include "Vault.hpp"

std::string Vault::key = "";
std::filesystem::path Vault::vaultPath = std::filesystem::current_path() / ".token_vault.enc";

void Vault::init() {
    std::cout << vaultPath << "\n";
}

std::filesystem::path Vault::getVaultPath() {
    return vaultPath;
}

bool Vault::vaultExists() {
    struct stat sb;
    return stat(vaultPath.c_str(), &sb) == 0;
}
