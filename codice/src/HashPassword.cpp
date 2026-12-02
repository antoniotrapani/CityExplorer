#include "HashPassword.h"
#include "include/picosha2.h"

std::string calcolaHash(const std::string& password) {
    return picosha2::hash256_hex_string(password);  
}