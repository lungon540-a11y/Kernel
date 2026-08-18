#pragma once
#include <stdexcept>

#include <curl/curl.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include "oxorany.h"
#include "StrEnc.h"

static std::string EXP = "";

bool bInitDone;
using namespace std;

using json = nlohmann::ordered_json;
bool bValid = false, lolo = false;
std::string g_Token, g_Auth;
char GetServerText[256];
bool owioqj287bsbdus = false;

struct MemoryStruct {
    char *memory;
    size_t size;
};

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    auto *mem = (struct MemoryStruct *) userp;

    mem->memory = (char *) realloc(mem->memory, mem->size + realsize + 1);
    if (mem->memory == nullptr) {
        return 0;
    }

    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;

    return realsize;
}

size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata) {
    auto *response = (std::string *) userdata;
    response->append(ptr, size * nmemb);
    return size * nmemb;
}

static size_t WriteCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    ((std::string *) userp)->append((char *) contents, size * nmemb);
    return size * nmemb;
}

#define RESET   "\033[0m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define RED     "\033[31m"

void printColorMessage(const std::string& message, const std::string& color) {
    std::cout << color << message << RESET << std::endl;
}

int check_vpn() {
    FILE *fp = popen(oxorany("ip rule | grep 'tun0'"), "r");
    if (fp == NULL) {
        perror(oxorany("popen failed"));
        return -1;
    }
    char buffer[128];
    if (fgets(buffer, sizeof(buffer), fp) != NULL) {
        pclose(fp);
        return 1;
    }
    
    pclose(fp);
    return 0;
}

void check_vpn_loop() {
    while (true) {
        if (check_vpn()) {
            printColorMessage(oxorany("Please Turn Off VPN."), RED);
            exit(1);
        }
        sleep(0.1);
    }
}

std::string performHttpPost(const std::string& url, const std::string& data) {
    CURL *curl;
    CURLcode res;
    struct MemoryStruct chunk;
    chunk.memory = (char *)malloc(1);
    chunk.size = 0;

    curl = curl_easy_init();
    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);

        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 2L);

        res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            std::string errMsg = curl_easy_strerror(res);
            curl_easy_cleanup(curl);
            if (chunk.memory) free(chunk.memory);
            return errMsg;
        }

        curl_easy_cleanup(curl);
    }

    std::string response(chunk.memory, chunk.size);
    if (chunk.memory) free(chunk.memory);
    return response;
}

std::string Login(const char *user_key) {
    if (check_vpn()) {
        return oxorany("Vui lòng tắt VPN trước khi tiếp tục.");
    }
    char build_id[64] = {0};
    __system_property_get(oxorany("ro.build.display.id"), build_id);
    char build_hardware[64] = {0};
    __system_property_get(oxorany("ro.hardware"), build_hardware);

    std::string bKeyID;
    bKeyID.reserve(128);

    bKeyID += build_id;
    bKeyID += build_hardware;
    if (!bKeyID.empty()) {
        size_t pos = bKeyID.find(' ');
        while (pos != std::string::npos) {
            bKeyID.replace(pos, 1, "");
            pos = bKeyID.find(' ', pos);
        }
    }

    std::string UUID = bKeyID;
    std::string errMsg;

    struct MemoryStruct chunk{};
    chunk.memory = (char *) malloc(1);
    chunk.size = 0;

    CURL *curl;
    CURLcode res;
    curl = curl_easy_init();
    if (curl) {
        std::string api_key = oxorany("https://raiyan.fun/connect");
        curl_easy_setopt(curl, CURLOPT_URL, (api_key.c_str()));
        curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl, CURLOPT_DEFAULT_PROTOCOL, "https");
  
        struct curl_slist *headers = NULL;
        headers = curl_slist_append(headers, StrEnc("@;Ls\\(KP4Qrop`b#d3094/r1cf<c<=H)AiiBG6i|Ta66s2[", 47).c_str());
  
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        char data[4096];
        sprintf(data, StrEnc("qu2yXK,YkJyGD@ut0.u~Nb'5(:.:chK", 31).c_str(), user_key, UUID.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *) &chunk);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        std::string response = performHttpPost(api_key, data);

        res = curl_easy_perform(curl);
        if (res == CURLE_OK) {
            try {
                json result = json::parse(chunk.memory);
                if (result[std::string(oxorany("status"))] == true) {
                    std::string token = result[std::string(oxorany("data"))][std::string(oxorany("token"))].get<std::string>();
                    time_t rng = result[std::string(oxorany("data"))][std::string(oxorany("rng"))].get<time_t>();
                    if (rng + 30 > time(0)) {
                        std::string auth = StrEnc("Q*) ", 4).c_str();
                        auth += std::string(oxorany("-"));
                        auth += user_key;
                        auth += std::string(oxorany("-"));
                        auth += UUID;
                        auth += std::string(oxorany("-"));
                        auth += StrEnc("-2:uwZdV^%]?{{wHs2V,+(^NJU;kC*_{", 32).c_str();
      
                        std::string outputAuth = Tools::CalcMD5(auth);
                        g_Token = token;
                        g_Auth = outputAuth;
                        bValid = g_Token == g_Auth;
                    }
                } else {
                    errMsg = result[StrEnc("LW(3(c", 6).c_str()].get<std::string>();
                }
            } catch (json::exception &e) {
                errMsg = "{";
                errMsg += e.what();
                errMsg += "}\n{";
                errMsg += chunk.memory;
                errMsg += "}";
            }
        } else {
            errMsg = curl_easy_strerror(res);
        }
    }
    curl_easy_cleanup(curl);
    return bValid ? "OK" : errMsg.c_str();
}
