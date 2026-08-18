#include <cstdio>
#include <unistd.h>
#include <cstdlib>
#include <fcntl.h>
#include <dirent.h>
#include <pthread.h>
#include <fstream>
#include <cstring>
#include <ctime>
#include <malloc.h>
#include <iostream>
#include <fstream>
#include <sys/system_properties.h>
#include <ctime>
#include <string>  // Include this header for std::string
#include <iostream>
#include <main.h>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include "external/json.hpp"
#include "Login/Jni_Stuff.h"


void ensure_vpn_running() {
    while (1) {
        int vpn_status = check_vpn();
        if (vpn_status == 0) {          
        } else if (vpn_status == 1) {
            printf("DON'T USE VPN!!!!!!.\n");
        }
    }
}



int main() {
    // Xóa màn hình
    // std::string command = oxorany("su -c 'am start -a android.intent.action.VIEW -d \"https://t.me/anekolol\" -n org.telegram.messenger/org.telegram.ui.LaunchActivity'");
    // system(command.c_str());
    // system(oxorany("clear"));
    // system(oxorany("clear"));
if (check_vpn()) {
        std::cout << oxorany("Please Turn Off VPN.\n");
        return 1;
    }
if (check_vpn()) {
        std::cout << oxorany("Please Turn Off VPN.\n");
        return 1;
    }
    std::string key;
    std::ifstream keyFile(oxorany("/storage/emulated/0/Android/data/com.dts.freefireth/key.txt"));

    bool need_key = true;
    if (keyFile.is_open()) {
        std::getline(keyFile, key);
        keyFile.close();
        std::cout << oxorany("Save Key.\n");

        // Kiểm tra VPN
        if (check_vpn()) {
            std::cout << oxorany("Please Turn Off VPN.\n");
            return 1;
        }

        // Chuyển đổi std::string key sang const char* để gọi hàm Login
        std::string err = Login(key.c_str());
        if (err == "OK") {
            need_key = false;
        } else {
            std::cout << oxorany("Error: ") << err << "\n";
        }
    }

    if (need_key) {
        std::cout << oxorany("Please Login! (Copy Key to Clipboard)\n");
        std::cout << oxorany("Enter Key: ");
        std::cin >> key;

        std::ofstream outFile(oxorany("/storage/emulated/0/Android/data/key.txt"));
        outFile << key;
        outFile.close();
    }

    // Kiểm tra VPN
    if (check_vpn()) {
        std::cout << oxorany("Please Turn Off VPN.\n");
        return 1;
    }

    // Chuyển đổi std::string key sang const char* để gọi hàm Login
    std::string err = Login(key.c_str());

    // Kiểm tra kết quả đăng nhập và tiếp tục thực hiện các bước còn lại
    if (err == oxorany("OK")) {
        if (check_vpn()) {
            std::cout << oxorany("Please Turn Off VPN.\n");
            return 1;
        }
        if (bValid && g_Auth == g_Token) {
            if (check_vpn()) {
                std::cout << oxorany("Please Turn Off VPN.\n");
                return 1;
            }
            std::cout << oxorany("Login Success!\n");
            
			
			std::string input;
	screen_config();
                init_screen_x = screen_x + screen_y;
                init_screen_y = screen_y + screen_x;
				
                 screen_config();                 			
                if (!init_egl(init_screen_x, init_screen_y)) {
                    exit(0);
                }
                ImGui_init();  
                DrawInit();
                new std::thread(TouchScreenHandle);
                new std::thread(AimBotAuto);

                while (1) {
                    tick();  
                }
                shutdown();
			
            
        } else {
            if (check_vpn()) {
                std::cout << oxorany("Please Turn Off VPN.\n");
                return 1;
            }
            if (check_vpn()) {
                std::cout << oxorany("Please Turn Off VPN.\n");
                return 1;
            }
            // Hiển thị thông báo lỗi khi bValid hoặc g_Auth không đúng
            std::cout << oxorany("Lỗi: Đăng nhập không thành công!\n");
        }
    } else if (!err.empty()) {
        if (check_vpn()) {
            std::cout << oxorany("Please Turn Off VPN.\n");
            return 1;
        }
        // Hiển thị thông báo lỗi khi có lỗi không phải "OK"
        std::cout << oxorany("Error: ") << err << "\n";
    }

    return 0;
}

/*
int main() {
	
	
	
}*/

/*
int main() {
	
	
	
}*/

///https://t.me/gamesourcevip

// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip
// https://t.me/gamesourcevip