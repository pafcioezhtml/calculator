#include "calc_engine.inc"
#include <cstring>

extern "C" {

char* calc_eval(const char* expr, char** error) {
    if (error) *error = nullptr;
    try {
        std::string result = Parser(expr).parse().str();
        return strdup(result.c_str());
    } catch (const std::exception& e) {
        if (error) *error = strdup(e.what());
        return nullptr;
    } catch (...) {
        if (error) *error = strdup("unknown error");
        return nullptr;
    }
}

}
