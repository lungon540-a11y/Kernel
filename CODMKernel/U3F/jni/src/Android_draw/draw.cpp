/*#include <draw.h>
#include <base64.h>
#include <stb_image.h>
#include <imgui_image.h>
#include "macros.h"
#include "Memory/Memory.h"
#include "Memory/PatternScanner.h"
#include "include.h"
#include "logo.h"
#include "oxorany.h"*/


#include <draw.h>
#include <base64.h>
#include <stb_image.h>
#include <imgui_image.h>
#include <sstream>
#include <time.h>

#include <map>
#include <time.h>
#include "include.h"
#include "macros.h"
#include "Memory/Memory.h"
#include "Memory/PatternScanner.h"
#include "include/Logo/logo.h"
#include "oxorany.h"
#include "native_surface/ANativeWindowCreator.h"
#include "Vector3.hpp"
#include "Quaternion.hpp"


using namespace Memory;



void *handle;// 动态库方案
EGLDisplay display = EGL_NO_DISPLAY;
EGLConfig config;
EGLSurface surface = EGL_NO_SURFACE;
ANativeWindow *native_window;
ANativeWindow *(*createNativeWindow)(const char *surface_name, uint32_t screen_width, uint32_t screen_height, bool author);
EGLContext context = EGL_NO_CONTEXT;
long int kh;
Screen full_screen;
int Orientation = 0;
int screen_x = 0, screen_y = 0;
int init_screen_x = 0, init_screen_y = 0;
bool g_Initialized = false;




string exec(string command) {
    char buffer[128];
    string result = "";
    // Open pipe to file
    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) {
        return "popen failed!";
    }
    // read till end of process:
    while (!feof(pipe)) {
        // use buffer to read and add to result
        if (fgets(buffer, 128, pipe) != nullptr){
            result += buffer;
        }
    }
    pclose(pipe);
    return result;
}
bool screenHide;

/*
int init_egl(int _screen_x, int _screen_y, bool log){
    void* sy = get_createNativeWindow(); // 适配9-13安卓版本
    createNativeWindow = (ANativeWindow *(*)(const char *, uint32_t, uint32_t, bool))(sy);
    native_window = createNativeWindow("Ssage", _screen_x, _screen_y, false);
    ANativeWindow_acquire(native_window);
    display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) {
        printf("eglGetDisplay error=%u\n", glGetError());
        return -1;
    }
    if(log){
        printf("eglGetDisplay ok\n");
    }
    if (eglInitialize(display, 0, 0) != EGL_TRUE) {
        printf("eglInitialize error=%u\n", glGetError());
        return -1;
    }
    if(log){
        printf("eglInitialize ok\n");
    }
    EGLint num_config = 0;
    const EGLint attribList[] = {
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
            EGL_BLUE_SIZE, 5,   //-->delete
            EGL_GREEN_SIZE, 6,  //-->delete
            EGL_RED_SIZE, 5,    //-->delete
            EGL_BUFFER_SIZE, 32,  //-->new field
            EGL_DEPTH_SIZE, 16,
            EGL_STENCIL_SIZE, 8,
            EGL_NONE
    };
    if (eglChooseConfig(display, attribList, nullptr, 0, &num_config) != EGL_TRUE) {
        printf("eglChooseConfig  error=%u\n", glGetError());
        return -1;
    }
    if(log){
        printf("num_config=%d\n", num_config);
    }
    if (!eglChooseConfig(display, attribList, &config, 1, &num_config)) {
        printf("eglChooseConfig  error=%u\n", glGetError());
        return -1;
    }
    if(log){
        printf("eglChooseConfig ok\n");
    }
    EGLint egl_format;
    eglGetConfigAttrib(display, config, EGL_NATIVE_VISUAL_ID, &egl_format);
    ANativeWindow_setBuffersGeometry(native_window, 0, 0, egl_format);
    const EGLint attrib_list[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
    context = eglCreateContext(display, config, EGL_NO_CONTEXT, attrib_list);
    if (context == EGL_NO_CONTEXT) {
        printf("eglCreateContext  error = %u\n", glGetError());
        return -1;
    }
    if(log){
        printf("eglCreateContext ok\n");
    }
    surface = eglCreateWindowSurface(display, config, native_window, nullptr);
    if (surface == EGL_NO_SURFACE) {
        printf("eglCreateWindowSurface  error = %u\n", glGetError());
        return -1;
    }
    if(log){
        printf("eglCreateWindowSurface ok\n");
    }
    if (!eglMakeCurrent(display, surface, surface, context)) {
        printf("eglMakeCurrent  error = %u\n", glGetError());
        return -1;
    }
    if(log){
        printf("eglMakeCurrent ok\n");
    }
    return 1;
}*/



int init_egl(int _screen_x, int _screen_y, bool log)
{  
  FILE *fp;
    char buffer[1024];

    fp = popen("settings put system block_untrusted_touches 0", "r");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        //printf("[+] 正在执行指令信任所有触摸\n[+] %s", buffer);
    }
    pclose(fp);
//system ("settings put system block_untrusted_touches 0");

system ("settings put global block_untrusted_touches 0 > /dev/null 2>&1");
system ("settings put secure block_untrusted_touches 0 > /dev/null 2>&1");

 
    bool sgfop;
	
    string sfflp;
    cout << "[+] HideScreenRecorder? 1[YES] 2[NO]: ";
    
    cin >> sfflp;
    if (sfflp == "1")
        sgfop = true;
    else
        sgfop = false;
   

if (sgfop)
{
printf("[+] Enable\n");
 ::native_window = android::ANativeWindowCreator::Create("AImGui", _screen_x, _screen_y, true);
	}
	
	if (!sgfop)//关闭方露萍
{
printf("[+] Disable\n");
	
    
native_window = android::ANativeWindowCreator::Create("Ssage", _screen_x, _screen_y, false);
	}
    

     
     
     ANativeWindow_acquire(native_window);
     display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
     if (display == EGL_NO_DISPLAY)
     {
         printf("获取显示设备失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("获取显示设备成功\n");
     }
     if (eglInitialize(display, 0, 0) != EGL_TRUE)
     {
         printf("初始化EGL失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("初始化EGL成功\n");
     }
     EGLint num_config = 0;
     const EGLint attribList[] = {
         EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
         EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
         EGL_BLUE_SIZE, 5,     //-->删除
         EGL_GREEN_SIZE, 6,    //-->删除
         EGL_RED_SIZE, 5,      //-->删除
         EGL_BUFFER_SIZE, 32, //-->新增字段
         EGL_DEPTH_SIZE, 16,
         EGL_STENCIL_SIZE, 8,
         EGL_NONE};
     if (eglChooseConfig(display, attribList, nullptr, 0, &num_config) != EGL_TRUE)
     {
         printf("选择配置失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("配置数量：%d\n", num_config);
     }
     if (!eglChooseConfig(display, attribList, &config, 1, &num_config))
     {
         printf("选择配置失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("选择配置成功\n");
     }
     EGLint egl_format;
     eglGetConfigAttrib(display, config, EGL_NATIVE_VISUAL_ID, &egl_format);
     ANativeWindow_setBuffersGeometry(native_window, 0, 0, egl_format);
     const EGLint attrib_list[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
     context = eglCreateContext(display, config, EGL_NO_CONTEXT, attrib_list);
     if (context == EGL_NO_CONTEXT)
     {
         printf("创建上下文失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("创建上下文成功\n");
     }
     surface = eglCreateWindowSurface(display, config, native_window, nullptr);
     if (surface == EGL_NO_SURFACE)
     {
         printf("创建表面失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("创建表面成功\n");
     }
     if (!eglMakeCurrent(display, surface, surface, context))
     {
         printf("设置当前上下文失败，错误码：%u\n", glGetError());
         return -1;
     }
     if (log)
     {
         printf("设置当前上下文成功\n");
     }
     return 1;
     
    
}
/*

void screen_config(){
    std::string window_size = exec("wm size");
    sscanf(window_size.c_str(),"Physical size: %dx%d",&screen_x, &screen_y);
    full_screen.ScreenX = screen_x;
    full_screen.ScreenY = screen_y;
    std::thread *orithread = new std::thread([&] {
        while(true){
            Orientation = atoi(exec("dumpsys display | grep 'mCurrentOrientation' | cut -d'=' -f2").c_str());
			if(Orientation == 0 || Orientation == 2){
                screen_x = full_screen.ScreenX;
                screen_y = full_screen.ScreenY;
            }
            if(Orientation == 1 || Orientation == 3){
                screen_x = full_screen.ScreenY;
                screen_y = full_screen.ScreenX;
            }
       std::this_thread::sleep_for(0.5s);
        }
    });
    orithread->detach();
}
*/

/*
void screen_config(){
    std::string window_size = exec("wm size");
    sscanf(window_size.c_str(),"Physical size: %dx%d",&screen_x, &screen_y);
    full_screen.ScreenX = screen_x;
    full_screen.ScreenY = screen_y;
    std::thread *orithread = new std::thread([&] {
        while(true){
            Orientation = atoi(exec("dumpsys display | grep 'mCurrentOrientation' | cut -d'=' -f2").c_str());
			if(Orientation == 0 || Orientation == 2){
                screen_x = full_screen.ScreenX;
                screen_y = full_screen.ScreenY;
            }
            if(Orientation == 1 || Orientation == 3){
                screen_x = full_screen.ScreenY;
                screen_y = full_screen.ScreenX;
            }
       std::this_thread::sleep_for(0.5s);
        }
    });
    orithread->detach();
}
*/

void screen_confix(){
  //std::string window_size = exec("wm size");
  //sscanf(window_size.c_str(),"Physical size: %dx%d",&screen_x,&screen_y);
  screen_x = 1080;
  screen_y = 2400;
  full_screen.ScreenX = screen_x;
  full_screen.ScreenY = screen_y;
      std::cout << "[+] 分辨率: " << screen_x << "x" << screen_y << std::endl;
  std::thread *orithread = new std::thread([&] {
    while(true){
      //Orientation = atoi(exec("dumpsys input | grep SurfaceOrientation | awk '{print $2}' | head -n 1").c_str());
      Orientation = atoi(exec("dumpsys display | grep 'mCurrentOrientation' | cut -d'=' -f2").c_str());
      if(Orientation == 0 || Orientation == 2){
        screen_x = full_screen.ScreenX;
        screen_y = full_screen.ScreenY;
      }
      if(Orientation == 1 || Orientation == 3){
        screen_x = full_screen.ScreenY;
        screen_y = full_screen.ScreenX;
      } else{
                         std::string tempstr = exec("dumpsys input |grep orientation | tail -n 1 | awk '{print $6}'");
                        int tempx = atoi(tempstr.substr(12,1).c_str());
                        if(tempx == 0 || tempx ==1 || tempx == 2 || tempx==3 ){
                            Orientation = tempx;
                            if(Orientation == 1 || Orientation == 3){
						        screen_x = full_screen.ScreenY;
                                screen_y = full_screen.ScreenX;
					        }else{
						        screen_x = full_screen.ScreenX;
                                screen_y = full_screen.ScreenY;
                            }
                        // printf("now orientation :%d\n",tempx);
                }
            }
      std::this_thread::sleep_for(0.5s);
    }
    
  });
  orithread->detach();
}

void screen_config(){

   	//获取分辨率
	// getWmSize(px,py);

    std::string window_size = exec("wm size");
    sscanf(window_size.c_str(),"Physical size: %dx%d",&screen_x,&screen_y);

    full_screen.ScreenX = screen_x;
    full_screen.ScreenY = screen_y;
    std::cout << "[+] 分辨率: " << screen_x << "x" << screen_y << std::endl;

    std::thread *orithread = new std::thread([&] {
        while(true){
			
				//正常机和不正常机
                    const char * tempstr = exec("dumpsys input | grep SurfaceOrientation | awk '{print $2}' | head -n 1").c_str();
                    if(strlen(tempstr)==2){
                    int tempx1 = atoi(tempstr);
                    if(tempx1 == 0){
                    Orientation = 0;
                    screen_x = full_screen.ScreenX;
                    screen_y = full_screen.ScreenY;
                    }else if(tempx1 == 2){
                    Orientation = 2;
                    screen_x = full_screen.ScreenX;
                    screen_y = full_screen.ScreenY;
                    }else if(tempx1 == 1){
                    Orientation = 1;
                    screen_x = full_screen.ScreenY;
                    screen_y = full_screen.ScreenX;
                    }else if(tempx1 == 3){
                    Orientation = 3;
                    screen_x = full_screen.ScreenY;
                    screen_y = full_screen.ScreenX;
                    }
                    }
            else{
                         std::string tempstr = exec("dumpsys input |grep orientation | tail -n 1 | awk '{print $6}'");
                        int tempx = atoi(tempstr.substr(12,1).c_str());
                        if(tempx == 0 || tempx ==1 || tempx == 2 || tempx==3 ){
                            Orientation = tempx;
                            if(Orientation == 1 || Orientation == 3){
						        screen_x = full_screen.ScreenY;
                                screen_y = full_screen.ScreenX;
					        }else{
						        screen_x = full_screen.ScreenX;
                                screen_y = full_screen.ScreenY;
                            }
                        // printf("now orientation :%d\n",tempx);
                }
            }

     
            std::this_thread::sleep_for(1s);
        }
      
    });
    orithread->detach();
}
void ImGuiMenustyle()
{
	NumIo[1] = 300.0f;                                                  
    NumIo[2] = 400.0f;
 	NumIo[3] = 240.0f;
    NumIo[4] = 13.0f;
  	NumIo[6] = 1500.0f;
    NumIo[5] = 650.0f;
    NumIo[7] = 160.0f;  
    NumIo[8] = 2.0f;  
    NumIo[9] = 7.8f; 
	NumIo[11] = 1000.0f;
	NumIo[13] = 0.0f;
}

int countss = 25;
bool IsAimLongAim = false;
int style = 1;



bool 加载系统字体(float size)
{
    char path[64]{0};
    char *filename = nullptr;
    const char *fontPath[] = { "/system/fonts", "/system/font", "/data/fonts" };
    for (auto tmp:fontPath) {
        if (access(tmp, R_OK) == 0) {
            strcpy(path, tmp);
            filename = path + strlen(tmp);
            break;
        }
    }
    if (!filename) {
        return false;
    }
    *filename++ = '/';
    strcpy(filename, "NotoSansCJK-Regular.ttc");
    if (access(path, R_OK) != 0) {
        strcpy(filename, "NotoSerifCJK-Regular.ttc");
        if (access(path, R_OK) != 0) {
            return false;
        }
    }
    ImGuiIO & io = ImGui::GetIO();
    static ImVector < ImWchar > ranges;
    if (ranges.empty()) {
        ImFontGlyphRangesBuilder builder;
        constexpr ImWchar Ranges[] {0x0020, 0x00FF, 0x0100, 0x024F, 0x0300, 0x03FF, 0x0400, 0x052F, 0x0600, 0x06FF, 0x0E00, 0x0E7F, 0x2DE0, 0x2DFF, 0x2000, 0x206F, 0x3000, 0x30FF, 0x31F0, 0x31FF, 0xFF00, 0xFFEF, 0x4E00, 0x9FAF, 0xA640, 0xA69F, 0x3131, 0x3163, 0xAC00, 0xD7A3, 0};
        builder.AddRanges(Ranges);
        builder.AddRanges(io.Fonts->GetGlyphRangesChineseSimplifiedCommon());
        builder.BuildRanges(&ranges);
    }
    ImFontConfig config;
    config.FontDataOwnedByAtlas = false;
    config.SizePixels = size;
    config.GlyphRanges = ranges.Data;
    config.OversampleH = 1;
    config.OversampleV = 1;
    return io.Fonts->AddFontFromFileTTF(path, 0, &config);
}


/*
void ImGui_init(){
    if (g_Initialized){
        return;
    }
	
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
	ImGuiStyle & style = ImGui::GetStyle();

	style.ScrollbarRounding = 1;	// 滚动条抓取角的半径
	style.ScrollbarSize /= 2;	// 垂直滚动条的宽度，水平滚动条的高度
	style.TabRounding = 1;		// 圆角
	style.WindowTitleAlign = ImVec2(0.5, 0.5); // 设置标题居中
	加载系统字体(35.0f);
    io.IniFilename = NULL;
    ImGui::StyleColorsDark();
    ImGui_ImplAndroid_Init(native_window);
    ImGui_ImplOpenGL3_Init("#version 300 es");
    
    ImGui::GetStyle().ScaleAllSizes(3.0f);
    g_Initialized = true;
}*/



/*
void ImGui_init(){
    if (g_Initialized){
        return;
    }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = NULL;
    ImGui::StyleColorsDark();//黑紫色主题 
    ImGui_ImplAndroid_Init(native_window);
    ImGui_ImplOpenGL3_Init("#version 300 es");
    加载系统字体(15.0f);
ImGui::GetStyle().ScaleAllSizes(3.0f);

    g_Initialized = true;
}*/



void ImGui_init() {
    if (g_Initialized) {
        return;
    }
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = NULL;

    // Custom style
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    // Modern and sleek color palette
  /*  colors[ImGuiCol_Text]                   = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
    colors[ImGuiCol_TextDisabled]           = ImVec4(0.60f, 0.60f, 0.60f, 1.00f);
    colors[ImGuiCol_WindowBg]               = ImVec4(0.13f, 0.14f, 0.15f, 1.00f);
    colors[ImGuiCol_ChildBg]                = ImVec4(0.13f, 0.14f, 0.15f, 1.00f);
    colors[ImGuiCol_PopupBg]                = ImVec4(0.13f, 0.14f, 0.15f, 0.98f);
    colors[ImGuiCol_Border]                 = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    colors[ImGuiCol_BorderShadow]           = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_FrameBg]                = ImVec4(0.20f, 0.21f, 0.22f, 1.00f);
    colors[ImGuiCol_FrameBgHovered]         = ImVec4(0.40f, 0.41f, 0.42f, 1.00f);
    colors[ImGuiCol_FrameBgActive]          = ImVec4(0.47f, 0.47f, 0.47f, 1.00f);
    colors[ImGuiCol_TitleBg]                = ImVec4(0.15f, 0.16f, 0.17f, 1.00f);
    colors[ImGuiCol_TitleBgActive]          = ImVec4(0.15f, 0.16f, 0.17f, 1.00f);
    colors[ImGuiCol_TitleBgCollapsed]       = ImVec4(0.13f, 0.14f, 0.15f, 0.75f);
    colors[ImGuiCol_MenuBarBg]              = ImVec4(0.20f, 0.21f, 0.22f, 1.00f);
    colors[ImGuiCol_ScrollbarBg]            = ImVec4(0.13f, 0.14f, 0.15f, 1.00f);
    colors[ImGuiCol_ScrollbarGrab]          = ImVec4(0.31f, 0.31f, 0.31f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabHovered]   = ImVec4(0.41f, 0.41f, 0.41f, 1.00f);
    colors[ImGuiCol_ScrollbarGrabActive]    = ImVec4(0.51f, 0.51f, 0.51f, 1.00f);
    colors[ImGuiCol_CheckMark]              = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_SliderGrab]             = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_SliderGrabActive]       = ImVec4(0.36f, 0.70f, 0.89f, 1.00f);
    colors[ImGuiCol_Button]                 = ImVec4(0.20f, 0.21f, 0.22f, 1.00f);
    colors[ImGuiCol_ButtonHovered]          = ImVec4(0.40f, 0.41f, 0.42f, 1.00f);
    colors[ImGuiCol_ButtonActive]           = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_Header]                 = ImVec4(0.20f, 0.21f, 0.22f, 1.00f);
    colors[ImGuiCol_HeaderHovered]          = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_HeaderActive]           = ImVec4(0.36f, 0.70f, 0.89f, 1.00f);
    colors[ImGuiCol_Separator]              = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);
    colors[ImGuiCol_SeparatorHovered]       = ImVec4(0.44f, 0.44f, 0.44f, 1.00f);
    colors[ImGuiCol_SeparatorActive]        = ImVec4(0.54f, 0.54f, 0.54f, 1.00f);
    colors[ImGuiCol_ResizeGrip]             = ImVec4(0.28f, 0.28f, 0.28f, 1.00f);
    colors[ImGuiCol_ResizeGripHovered]      = ImVec4(0.44f, 0.44f, 0.44f, 1.00f);
    colors[ImGuiCol_ResizeGripActive]       = ImVec4(0.54f, 0.54f, 0.54f, 1.00f);
    colors[ImGuiCol_Tab]                    = ImVec4(0.15f, 0.16f, 0.17f, 1.00f);
    colors[ImGuiCol_TabHovered]             = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_TabActive]              = ImVec4(0.20f, 0.21f, 0.22f, 1.00f);
    colors[ImGuiCol_TabUnfocused]           = ImVec4(0.15f, 0.16f, 0.17f, 1.00f);
    colors[ImGuiCol_TabUnfocusedActive]     = ImVec4(0.20f, 0.21f, 0.22f, 1.00f);
    colors[ImGuiCol_PlotLines]              = ImVec4(0.61f, 0.61f, 0.61f, 1.00f);
    colors[ImGuiCol_PlotLinesHovered]       = ImVec4(1.00f, 0.43f, 0.35f, 1.00f);
    colors[ImGuiCol_PlotHistogram]          = ImVec4(0.90f, 0.70f, 0.00f, 1.00f);
    colors[ImGuiCol_PlotHistogramHovered]   = ImVec4(1.00f, 0.60f, 0.00f, 1.00f);
    colors[ImGuiCol_TableHeaderBg]          = ImVec4(0.19f, 0.19f, 0.20f, 1.00f);
    colors[ImGuiCol_TableBorderStrong]      = ImVec4(0.31f, 0.31f, 0.35f, 1.00f);
    colors[ImGuiCol_TableBorderLight]       = ImVec4(0.23f, 0.23f, 0.25f, 1.00f);
    colors[ImGuiCol_TableRowBg]             = ImVec4(0.00f, 0.00f, 0.00f, 0.00f);
    colors[ImGuiCol_TableRowBgAlt]          = ImVec4(1.00f, 1.00f, 1.00f, 0.07f);
    colors[ImGuiCol_TextSelectedBg]         = ImVec4(0.33f, 0.67f, 0.86f, 0.35f);
    colors[ImGuiCol_DragDropTarget]         = ImVec4(0.33f, 0.67f, 0.86f, 1.00f);
    colors[ImGuiCol_NavHighlight]           = ImVec4(0.26f, 0.59f, 0.98f, 1.00f);
    colors[ImGuiCol_NavWindowingHighlight]  = ImVec4(1.00f, 1.00f, 1.00f, 0.70f);
    colors[ImGuiCol_NavWindowingDimBg]      = ImVec4(0.80f, 0.80f, 0.80f, 0.20f);
    colors[ImGuiCol_ModalWindowDimBg]       = ImVec4(0.80f, 0.80f, 0.80f, 0.35f);
*/
    // Customizing the rounding and padding for a sleeker look
    /*style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.WindowRounding = 4.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.TabRounding = 4.0f;

    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.WindowMenuButtonPosition = ImGuiDir_Left;  // Keep the menu button on the left

    style.DisplaySafeAreaPadding = ImVec2(4, 4);
    style.FramePadding = ImVec2(10, 6);  // Increased frame padding
    style.ItemSpacing = ImVec2(8, 4);    // Increased item spacing
    style.ItemInnerSpacing = ImVec2(8, 6);
    style.IndentSpacing = 25.0f;         // Increased indent spacing
    style.ScrollbarSize = 20.0f;         // Increased scrollbar size
    style.GrabMinSize = 12.0f;           // Increased grab size
*/
    
    // Cấu hình màu sắc
    
    

    

    // Các màu sắc tùy chỉnh
    style.FrameRounding = 4.0f;
    style.GrabRounding = 4.0f;
    style.WindowRounding = 4.0f;
    style.PopupRounding = 4.0f;
    style.ScrollbarRounding = 4.0f;
    style.TabRounding = 4.0f;

    style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
    style.WindowMenuButtonPosition = ImGuiDir_Left;  // Keep the menu button on the left

    style.DisplaySafeAreaPadding = ImVec2(4, 4);
    style.FramePadding = ImVec2(10, 6);  // Increased frame padding
    style.ItemSpacing = ImVec2(8, 4);    // Increased item spacing
    style.ItemInnerSpacing = ImVec2(8, 6);
    style.IndentSpacing = 25.0f;         // Increased indent spacing
    style.ScrollbarSize = 20.0f;         // Increased scrollbar size
    style.GrabMinSize = 12.0f;           // Increased grab size

    ImGui_ImplAndroid_Init(native_window);
    ImGui_ImplOpenGL3_Init("#version 300 es");

    // Load system font with increased size
 /*   ImFontConfig font_config;
    font_config.SizePixels = 22.0f;  // Increased font size
    io.Fonts->AddFontDefault(&font_config);
    io.FontGlobalScale = 1.0f;*/
	
	加载系统字体(26);
	

    g_Initialized = true;
}




void ResetImGui() {
    ImGui::DestroyContext();
    g_Initialized = false;
    ImGui_init();
}


ImColor TouchingColor = ImColor(255, 0, 0, 150);
void DrawInit()
{
	/*
pid = getPID(oxorany("com.dts.freefireth"));

libbase = get_module_base(pid, oxorany("libil2cpp.so"));
libbase1 = get_module_base(pid, oxorany("libunity.so"));


unity_bss = getbss(pid, "libunity.so");//获取bss基址
il2cpp_bss = getbss(pid, "libil2cpp.so");*/



pid = getPID(oxorany("com.garena.game.codm"));
g_pid = pid;
libbase = GetBase(oxorany("libil2cpp.so"))+0xC02B000;
libbase1 = GetBase(oxorany("libunity.so"))+0xD144000;
printf("lib: %p",libbase1);
ImGuiMenustyle();
}

struct AimStruct
{
    Vector3A ObjAim;  
	Vector3A MyObjAim;
    float ScreenDistance = 0;
    float WodDistance = 0; 
}Aim[100];

int findminat()
{
    float min = NumIo[3];
    int minAt = 999;
    for (int i = 0; i < MaxPlayerCount; i++)
    {
        if (Aim[i].ScreenDistance < min && Aim[i].ScreenDistance != 0)
        {
            min = Aim[i].ScreenDistance;
            minAt = i;
        }
    }
    if (minAt == 999)
    {
        Gmin = -1;
        return -1;
    }
    Gmin = minAt;   
    WorldDistance = Aim[minAt].WodDistance;
    return minAt;
}
float pos = 0.51;


void AimBotAuto()
{   
    bool isDown = false;
    // 是否按下触摸
    double leenx = 0.0f;
    // x轴速度
    double leeny = 0.0f;
    // y轴速度     
    double de = 1.5f;
    // 顶部不可触摸区域
   
    double tx = NumIo[5], ty = NumIo[6];
    // 触摸点位置

    float SpeedMin = 2.0f;
    // 临时触摸速度

    double w = 0.0f, h = 0.0f, cmp = 0.0f;
    // 宽度 高度 正切

    double ScreenX = screen_x, ScreenY = screen_y;
    // 分辨率(竖屏)PS:滑屏用的坐标是竖屏状态下的

    double ScrXH = ScreenX / 2.0f;
    // 一半屏幕X

    double ScrYH = ScreenY / 2.0f;
    // 一半屏幕X

    static float TargetX = 0;
    static float TargetY = 0;
    // 触摸目标位置
    
    Vector3A obj;
    
    float NowCoor[3];
   
    while (1)
    {		
		usleep(1000000 / 120);
		
		ImGuiIO& iooi = ImGui::GetIO();
		
		if (DrawIo[21] && iooi.MouseDown[0] && iooi.MousePos.x <= NumIo[6] + NumIo[7] && iooi.MousePos.y <= screen_y - NumIo[5] + NumIo[7] && iooi.MousePos.x >= NumIo[6] - NumIo[7] && iooi.MousePos.y >= screen_y - NumIo[5] - NumIo[7])
        {           
        	usleep(30000);      
            if (DrawIo[21] && iooi.MouseDown[0] && iooi.MousePos.x <= NumIo[6] + NumIo[7] && iooi.MousePos.y <= screen_y - NumIo[5] + NumIo[7] && iooi.MousePos.x >= NumIo[6] - NumIo[7] && iooi.MousePos.y >= screen_y - NumIo[5] - NumIo[7])
        	{
           		while (DrawIo[21] && iooi.MouseDown[0] && iooi.MousePos.x <= NumIo[6] + NumIo[7] && iooi.MousePos.y <= screen_y - NumIo[5] + NumIo[7] && iooi.MousePos.x >= NumIo[6] - NumIo[7] && iooi.MousePos.y >= screen_y - NumIo[5] - NumIo[7])
                {			
    				NumIo[6] = iooi.MousePos.x;
                    NumIo[5] = screen_y - iooi.MousePos.y;
					TouchingColor = ImColor(0, 220, 0, 150);
    				usleep(500);           				
                }		
				TouchingColor = ImColor(255, 0, 0, 150);
            }
        }
	
    
        
        if (!DrawIo[20])
        {           
			IsAimLongAim = false;
	        if (isDown == true)
            {
				usleep(1000);
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量 
                Touch_Up(6);
                // 抬起
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
        }

        findminat();
        // 获取目标

        if (Gmin == -1)
        {          
			IsAimLongAim = false;
            if (isDown == true)
            {
				usleep(1000);
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量 
                Touch_Up(6);
                // 抬起
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
        }
		
        obj.X = Aim[Gmin].ObjAim.X;
		if(wz == 0)
		{
        obj.Y = Aim[Gmin].ObjAim.Z + pos;
		}
		if(wz == 1)
		{
		obj.Y = Aim[Gmin].ObjAim.Z + pos;
		}
		if(wz == 2)
		{
        obj.Y = Aim[Gmin].ObjAim.Z - pos;
		}
        obj.Z = Aim[Gmin].ObjAim.Y;
        float cameras = matrix[3] * obj.X + matrix[7] * obj.Y + matrix[11] * obj.Z + matrix[15];
        Vector2A vpvp = WorldToScreen(obj,matrix,cameras);      
		float AimDs = sqrt(pow(px - vpvp.X, 2) + pow(py - vpvp.Y, 2));
		
        zm_y = vpvp.X;     
        zm_x = ScreenX - vpvp.Y;        
			
		if (zm_x == 0 && zm_y == 0)
		{
			if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量 
                Touch_Up(8);
                // 抬起
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
		}
		
		if (ToReticleDistance > NumIo[3])
		{
			if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量 
                Touch_Up(8);
                // 抬起
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
		}
		
        if (zm_x <= 0 || zm_x >= ScreenX || zm_y <= 0 || zm_y >= ScreenY)
        {          
            if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量 
                Touch_Up(8);
                // 抬起
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
        }
                         
        if (AimCount > 0)
        {                                
            if (isDown == false)
            {
                Touch_Down(8,(int)tx, (int)ty);
                isDown = true;
            }
			
			float Aimspeace = NumIo[4];

            if (zm_x > ScrXH)
            {
                TargetX = -(ScrXH - zm_x);
                TargetX /= Aimspeace;                                       
                if (TargetX + ScrXH > ScrXH * 2)
                    TargetX = 0;
            }
            if (zm_x < ScrXH)
            {
                TargetX = zm_x - ScrXH;
                TargetX /= Aimspeace;             
                if (TargetX + ScrXH < 0)
                    TargetX = 0;
            }
            if (zm_y > ScrYH)
            {
                TargetY = -(ScrYH - zm_y);
                TargetY /= Aimspeace;              
                if (TargetY + ScrYH > ScrYH * 2)
                    TargetY = 0;
            }
            if (zm_y < ScrYH)
            {
                TargetY = zm_y - ScrYH;
                TargetY /= Aimspeace;              
                if (TargetY + ScrYH < 0)
                  TargetY = 0;
            }
            
            if (TargetY >= 35 || TargetX >= 35 || TargetY <= -35 || TargetX <= -35)
            {
                if (isDown == true)
                {
                    tx = NumIo[5], ty = NumIo[6];
                    // 恢复变量
                    Touch_Up(8);
                    isDown = false;
                }
                usleep(NumIo[9] * 1000);
                continue;
            }           		
            tx += TargetX;
            ty += TargetY;		
			
            if (tx >= NumIo[5] + NumIo[7] || tx <= NumIo[5] - NumIo[7] || ty >= NumIo[6] + NumIo[7] || ty <= NumIo[6] - NumIo[7])
            {
                // 只要滑屏达到了边界，直接还原至中心
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量
                Touch_Up(8);
                // 抬起
                Touch_Down(8,(int)tx, (int)ty);
            } 
			
           	Touch_Move(8,(int)tx, (int)ty);
		}
		else
		{
			if (isDown == true)
            {
                tx = NumIo[5], ty = NumIo[6];
                // 恢复变量 
                Touch_Up(8);
                // 抬起
                isDown = false;
            }
            usleep(NumIo[9] * 1000);
            continue;
		}
		
        usleep(NumIo[9] * 1000);
    }
}


#include <vector>

// Hàm để lấy màu hiện tại từ mảng màu
ImColor GetCurrentColor(int index) {
    std::vector<ImColor> colors = {
        ImColor(255, 0, 0, 255),    // Red
        ImColor(255, 127, 0, 255),  // Orange
        ImColor(255, 255, 0, 255),  // Yellow
        ImColor(0, 255, 0, 255),    // Green
        ImColor(0, 0, 255, 255),    // Blue
        ImColor(75, 0, 130, 255),   // Indigo
        ImColor(148, 0, 211, 255)   // Violet
    };

    return colors[index % colors.size()];
}



static int colorIndex = 0;
static float timeAccumulator = 0.0f;
std::vector<std::string> addressStrings;
void UpdateColor(float deltaTime) {
    // Thời gian để chuyển đổi màu (ví dụ: mỗi 0.5 giây)
    const float colorChangeInterval = 0.5f;

    timeAccumulator += deltaTime;
    if (timeAccumulator >= colorChangeInterval) {
        timeAccumulator -= colorChangeInterval;
        colorIndex++;
    }
}



bool drawAddress;
bool drawBox;
bool drawLine;
bool drawPostion;
bool drawHealth;
bool drawDistance;
float disTanceDraw;
float hihihi;			
int isTeam;
int setBox;
float screenX = 2400;
float screenY = 1080;
int teamfuck;
float screendia = 2;
char PlayerName2[100]; 
bool getBull;
int getss;
bool isMatch;
int enemyCount;
int removes;
std::vector<long> addresses; 
// Biến toàn cục hoặc thành viên lớp để theo dõi thời gian và chỉ số màu


int screenh = 1080;
int screenw = 720;
long selectedAddress = 0;
long Team1 = 0;
long Team2 = 0;
long Team3 = 0;



/*
	static int selectedItem = 0;
const char* items[] = { "Item 1", "Item 2", "Item 3" }; // Thay thế bằng các mục của bạn

	long SSS = 0;
	py = screen_y/2;  
    px = screen_x/2;
    float top,right,left,bottom,x1,top1;   
    // 自瞄圈圈
    if (DrawIo[20])       
    {         
        ImGui::GetForegroundDrawList()->AddCircle({px, py}, NumIo[3],ImColor(255,255,0,255),0,2.5f);     
    }
       

      if (DrawIo[21])
    {	
        ImGui::GetForegroundDrawList()->AddRectFilled({0,0}, {px*2, py*2},ImColor(0,0,0,110));
        std::string ssf;  
        ssf += "Don't drop the control, long press and drag";
        auto textSize = ImGui::CalcTextSize(ssf.c_str(), 0, 25);
        ImGui::GetForegroundDrawList()->AddRectFilled({NumIo[6] - NumIo[7]/2, py*2 - NumIo[5] + NumIo[7]/2}, {NumIo[6] + NumIo[7]/2, py*2 - NumIo[5] - NumIo[7]/2},ImColor(255,0,0,120)); 
		ImGui::GetForegroundDrawList()->AddText(NULL,32,{NumIo[6] - (textSize.x / 2),py*2 - NumIo[5]},ImColor(255,255,255),ssf.c_str());                                                   
    }  
       

	Matrix = lsp(lsp(lsp(lsp(lsp(unity_bss + 0x79A0) + 0x498) + 0xF0) + 0x60) + 0x8) + 0xBC;
    long int Uworld = lsp(unity_bss + 0x76270);  // 读取游戏世界
	long int Uleve = lsp(Uworld + 0x8C);
    Arrayaddr = Uleve;
	
	
	memset(matrix, 0, 16);
    vm_readv(Matrix, matrix, 16 * 4);
        
    PlayerCount = 0; 
    AimCount = 0;
    AimObjCount = 0;
	
	
					
    for (int i = 0; i < countss; i++)
    {
        Objaddr = lsp(Arrayaddr + 4 * i);  // 遍历数量次数

		if (Objaddr == selectedAddress)
        {
            continue;
        }
	   
     /*  if (Objaddr == Team1)
        {
            continue;
        }
		
		if (Objaddr == Team2)
        {
            continue;
        }
		
		
		if (Objaddr == Team3)
        {
            continue;
        }
        // 自身坐标 
        Vector3A Z;
        vm_readv(selectedAddress + 0x54, &Z, sizeof(Z)); // 自己坐标
        // 敌人和物资坐标
        Vector3A D;
        vm_readv(Objaddr + 0x54, &D, sizeof(D)); // 对象坐标
		if(D.X == 0 && D.Y == 0 && D.Z == 0)
		{
		continue;
		}
        D.Z = D.Z + 0.5;
	 // 计算人物矩阵
        float camear_z = matrix[3] * D.X + matrix[7] * D.Z + matrix[11] * D.Y + matrix[15];	// 相机Z    
	    float camear_r = matrix[3] * D.X + matrix[7] * D.Z + matrix[11] * D.Y + matrix[15];	
	    float r_x = px + (matrix[0] * D.X + matrix[4] * (D.Z) + matrix[8] * D.Y + matrix[12]) / camear_z * px;	// 视角高
	    float r_y = py - (matrix[1] * D.X + matrix[5] * (D.Z - -0.37) + matrix[9] * D.Y + matrix[13]) / camear_z * py;	// ;视角宽
	    float r_w = py - (matrix[1] * D.X + matrix[5] * (D.Z + 3) + matrix[9] * D.Y + matrix[13]) / camear_z * py;		
		
		
		
            X = r_x - (r_y - r_w) / 4;
            Y = r_y;
            W = (r_y - r_w) / 3;
			
			right1 = X + (W / 1.12);
            x1 = X + W / 2;
            top = Y-W;
            bottom = Y+W;                 
            left = (X + W / 2) - W / 2.6f;
            right = X + W / 1.12f;	
			
		    float pmjl = sqrt(pow(r_x - px, 2) + pow(r_y - py, 2));
 
			float Distance = sqrt(pow(D.X - Z.X, 2) + pow(D.Z - Z.Z, 2) + pow(D.Y - Z.Y, 2));
            getUTF8(PlayerName, getPtr64(Objaddr + 0x80) + 0x14);
				
            
            if (W > 0)
            {
			if(DrawIo[20])
			{
			if(DrawIo[20])
			{
			Aim[AimCount].ObjAim = D;                            
             Aim[AimCount].ScreenDistance = sqrt(pow(px - r_x, 2) + pow(py - (Y - W / 1.5), 1));
			AimCount++;
			}
			}
			}
			
			
            
            if(W > 0)
            {    			
                if (DrawIo[1])
                {
					
                // 方框
                  ImGui::GetForegroundDrawList()->AddRect({left, top}, {right, bottom},ImColor(255,255,0), {1}, 0, {2});       
				}
                
             


if (DrawIo[2]) {
    // Draw line
    ImGui::GetForegroundDrawList()->AddLine({px, 118}, {left-5, top - 61},ImColor(255,255,0), {1.8}); 
    }
	
	if (DrawIo[3]) {
	std::string n;
    char buf[200];
    sprintf(buf, "%p", (void*)Objaddr);
   // 
    n += buf;

    auto textSize1 = ImGui::CalcTextSize(n.c_str(), nullptr, 29);
    绘制字体描边(22.5, x1 - (textSize1.x / 2), bottom, ImColor(248, 248, 255), n.c_str());

	         
    addressStrings.push_back(n);        
    }

    
	
	if(DrawIo[4]) {
              std::string a;
                a += std::to_string((int)Distance);
                a += "m";
                auto textSize1 = ImGui::CalcTextSize(a.c_str(), 0, 29);
                绘制字体描边(22.5,x1 - (textSize1.x / 2), bottom,ImColor(248,248,255),a.c_str());
}



                       
            }  
			MaxPlayerCount = AimCount;
			PlayerCount++;
        }          
		
	if(DrawIo[2])
	{
	char extra[100];
    sprintf(extra, "%d",PlayerCount);
    ImGui::GetForegroundDrawList()->AddText({px-5, 100}, ImColor(225,255,255), extra); 
    }
}*/



float disEsp= 285,disAim = 285;
float valuee,valuee1,valuee2,valuee3,valuee4,valuee5,valuee6;
void Draw()
{
	float top,right,left,bottom,x1,top1;  
	py = screen_y / 2;
    px = screen_x / 2;
    // 自瞄圈圈
       
          if (DrawIo[20])       
    {         
        ImGui::GetForegroundDrawList()->AddCircle({px, py}, NumIo[3],ImColor(255,255,0,255),0,2.5f);     
    }
       

    if (DrawIo[21])
    {	
        ImGui::GetForegroundDrawList()->AddRectFilled({0,0}, {px*2, py*2},ImColor(0,0,0,110));
        std::string ssf;  
        ssf += "Don't drop the control, long press and drag";
        auto textSize = ImGui::CalcTextSize(ssf.c_str(), 0, 25);
        ImGui::GetForegroundDrawList()->AddRectFilled({NumIo[6] - NumIo[7]/2, py*2 - NumIo[5] + NumIo[7]/2}, {NumIo[6] + NumIo[7]/2, py*2 - NumIo[5] - NumIo[7]/2},ImColor(255,0,0,120)); 
		ImGui::GetForegroundDrawList()->AddText(NULL,32,{NumIo[6] - (textSize.x / 2),py*2 - NumIo[5]},ImColor(255,255,255),ssf.c_str());                                                   
    }  
       

    
//0x1BAD0+0x80+0x10+0x10+0xC8
	//0x15DED0+0x28+0x108
	//0x173EB8+0x20+0x108
	//0x182490+0x8+0x8+0xC0
	Matrix = ReadPtr(ReadPtr(libbase1 + 0x185328) + 0x20) + 0x108;
	/*long set_pos = ReadPtr(ReadPtr(ReadPtr(libbase1 + 0x182490) + 0x8) + 0x8);
	long xx = set_pos+0xC0;
	long yy = set_pos+0xC4;
	long zz = set_pos+0xC8;*/
	//0x3A2548+0x200+0x108+0x18+0x28+0x20
	//0xD7128+0x188+0x78+0x58+0x18+0x28+0x20
	//0xE3FC0+0x188+0x78+0x58+0x18+0x28+0x20
    long int Uworld = Memory::ReadPtr(Memory::ReadPtr(Memory::ReadPtr(Memory::ReadPtr(Memory::ReadPtr(libbase1 + 0xE3FC0)+0x188)+0x78)+0x58)+0x18);   // player
	long int Uleve = Memory::ReadPtr(Uworld + 0x28);
	long getCount = ReadPtr(Uworld+0x30);
    Arrayaddr = Uleve + 0x20;
	long ptrCoubt = Arrayaddr - 0x20;
	
	//0x1BB88+0x4F8+0x1D0+0x200+0x150+0x18
	//0x1BB88+0x4F8+0x1D0+0x200+0x150+0x18
	long Cunt = ReadPtr(ptrCoubt);

	int count = getDword(Uleve + 0xC); // 阵列数量
	oneself = Memory::ReadPtr(Arrayaddr);
	

	//int count = getDword(Uleve + 0xC); // 阵列数量
	
	//0x1C338+0x568+0x50+0x2B0+0xC8+0x130
	//0x15200+0x80+0xE0+0x648+0x38+0x130
	
	
	//----Memory----//
	/*Write<float>(oneself+0x55C,valuee);//jump
	Write<float>(oneself+0x3DC,valuee1);//ExperToughRate
	Write<float>(oneself+0x3D8,valuee2);//m_MoveSpeedScale
	Write<float>(oneself+0x3D0,valuee3);//m_AttackScale
	Write<float>(oneself+0x3CC,valuee4);//m_FlashBangTimeScale
	Write<float>(oneself+0x74,valuee5);//m_SkydivingRotateY
	Write<float>(oneself+0x43C,valuee6);//m_lastDyingTime*/
	//----Memory----//
	
	
	
	int counttt = getCount;
	long fire = ReadPtr(ReadPtr(ReadPtr(ReadPtr(ReadPtr(libbase+0x15200)+0x80)+0xE0)+0x648)+0x38);
	
	int firechek = Read<int>(fire+0x130);
	
    memset(matrix, 0, 16);
    vm_readv(Matrix, matrix, 16 * 4);
        
    PlayerCount = 0; 
    AimCount = 0;
    AimObjCount = 0;
	
	
	if(isMatch == 0) {
	enemyCount = 10;
	}
	
	if(isMatch == 1) {
	enemyCount = 110;
	}
	
	
	//0x48 team
    for (int i = 0; i < 10; i++) //CS = 10 //BR = 10~25
    {
        Objaddr = Memory::ReadPtr(Arrayaddr +i*8);  // 遍历数量次数
       	
		Myteam = Read<uint64_t>(oneself + 0x50); //自己阵营地址
		
		team = Read<uint64_t>(Objaddr + 0x50);	
		
		long get_pawn = ReadPtr(ReadPtr(oneself + 0x358)+0x130)+0x0;
		
		if(oneself == Objaddr)
		{
		continue;
		}
        
  
		
		float Health = getFloat(Objaddr + 0x34);
		
		if(Health <= 0)
		{
		continue;
		}
		
		if (team == Myteam)
		{
		continue;
		}
		
	
        // 自身坐标 
        Vector3A Z;
        vm_readv(oneself + 0x5E4, &Z, sizeof(Z)); // posX
        //
        Vector3A D;
	
        vm_readv(Objaddr + 0x5E4, &D, sizeof(D)); // posX
		if(D.X == 0 && D.Y == 0 && D.Z == 0)
		{
		continue;
		}
		
		
		
		
		//Quaternion q = GetAimbotQuaternion(localPlayer, enemy);
		
	   
		
     
      //  D.Z = D.Z + 0.5;
	 // 计算人物矩阵
        float camear_z = matrix[3] * D.X + matrix[7] * D.Z + matrix[11] * D.Y + matrix[15]; // 相机Z

        float camear_r = matrix[3] * D.X + matrix[7] * D.Z + matrix[11] * D.Y + matrix[15];
        /*
        float r_x = px + (matrix[0] * D.X + matrix[4] * (D.Z) + matrix[8] * D.Y + matrix[12]) / camear_z * px;	// 视角高
         float r_y = py - (matrix[1] * D.X + matrix[5] * (D.Z - 0.3) + matrix[9] * D.Y + matrix[13]) / camear_z * py;	// ;视角宽
         float r_w = py - (matrix[1] * D.X + matrix[5] * (D.Z + 2) + matrix[9] * D.Y + matrix[13]) / camear_z * py;
              */

        float r_x = px + (matrix[0] * D.X + matrix[4] * (D.Z) + matrix[8] * D.Y + matrix[12]) / camear_z * px;         // 视角高
        float r_y = py - (matrix[1] * D.X + matrix[5] * (D.Z - -0.37) + matrix[9] * D.Y + matrix[13]) / camear_z * py; // ;视角宽
        float r_w = py - (matrix[1] * D.X + matrix[5] * (D.Z + 3) + matrix[9] * D.Y + matrix[13]) / camear_z * py;
            X = (r_x - (r_y - r_w) / 4);
	        Y = r_y;
	        W = (r_y - r_w) / 2;
			
			right1 = X + (W / 1.12);
            x1 = X + W / 2;
            top = Y-W;
            bottom = Y+W;                 
            left = (X + W / 2) - W / 2.6f;
            right = X + W / 1.12f;	
			
			float MIDDLE = X + W / 2;
         	float BOTTOM = Y + W;
		 	float TOP = Y - W;
			float middleX = left + (right - left) / 2;
			
			
		    float pmjl = sqrt(pow(r_x - px, 2) + pow(r_y - py, 2));
 
			float Distance = sqrt(pow(D.X - Z.X, 2) + pow(D.Z - Z.Z, 2) + pow(D.Y - Z.Y, 2));
        
			long NameAddr=ReadPtr(Objaddr+0x148)+0x14;
			
		     getUTF8(PlayerName, NameAddr);
		float distanceToCenter = sqrt(pow(r_x - px, 2) + pow(r_y - py, 2));	  
			// if (distanceToCenter <= NumIo[3]) {
         //   Write<float>(get_pawn + 0x358, q.x);
        //    Write<float>(get_pawn + 0x35C, q.y);
       //   Write<float>(get_pawn + 0x360, q.z);
         //  Write<float>(get_pawn + 0x364, q.w);
	   
    // Ghi góc xoay vào bộ nhớ
    
	
	
	
	
				
				
				
			 
			 
			 
		
	
		if (Distance <= disAim) {
			
				
			
                if (W > 0)
            {
				
				
				
				
			if(DrawIo[20])
			{
			if(DrawIo[24] == false || DrawIo[24] && DrawIo[22] == false || (DrawIo[22]) && DrawIo[23] == false || DrawIo[23])
			{
			//if(firechek == 1) {
			Aim[AimCount].ObjAim = D;                            
            Aim[AimCount].ScreenDistance = sqrt(pow(px - r_x, 2) + pow(py - (Y - W / 1.5), 1));
            Aim[AimCount].ScreenDistance = Distance;
			AimCount++;
			}
			}
			}
			
			if(DrawIo[25])
            {             
                if(Y>py-W and Y<py+W and X+60>px-(W/2) and X+10<px+(W/2)){//因为没有准星只能这样判断 可能有误差 
			
				
                NumIo[3]++;
                wz=0;
                Vector3A obj;   
                obj.Y = Aim[Gmin].ObjAim.Z + 0.51;              
                NumIo[3]=500.0f;       
						
	       }
         }		
       }

     
			if (Distance <= disEsp) {

		if(W > 0) {
		
            if (drawBox) {
		    	
              }
			  
			  if(drawPostion) {
             
              }

              if (drawHealth) {
    // Tính chiều cao của hộp
    float boxHeight = bottom - top;

    // Vẽ viền của thanh máu
    ImGui::GetForegroundDrawList()->AddRect({left - 12, top}, {left - 2, bottom}, ImColor(255, 255, 255), 2.5f, 0, 2.8f);
    
    // Kiểm tra mức độ sức khỏe và vẽ thanh máu tương ứng
    if (Health > 100) {
        ImGui::GetForegroundDrawList()->AddRectFilled({left - 11, top}, {left - 3, bottom}, ImColor(255, 0, 0), 2.5f, 0);
    } else if (Health > 0 && Health <= 100) {
        float healthBarHeight = boxHeight * (Health / 100.0f);
        ImGui::GetForegroundDrawList()->AddRectFilled({left - 11, bottom - healthBarHeight}, {left - 3, bottom}, ImColor(255, 0, 0), 2.5f, 0);
    }
}

			  

			  
			  if(drawDistance) {
		      std::string s;
              s += std::to_string((int)Distance);
              s += "m";
              auto textSize1 = ImGui::CalcTextSize(s.c_str(), 0, 29);
               绘制字体描边(22.5,x1 - (textSize1.x / 2), bottom,ImColor(248,248,255),s.c_str());
			   
			   char mz[50];
               sprintf(mz, "%s", PlayerName);
               auto textSize = ImGui::CalcTextSize(mz);
               // Điều chỉnh tọa độ để tên người chơi nằm chính giữa và phía trên hộp một chút
               float textX = middleX - (textSize.x / 2);
               float textY = top - textSize.y - 5;
			   绘制加粗文本(25, textX, textY, ImColor(ImVec4(255/255.f, 255/255.f, 258/255.f, 0.95f)),ImColor(ImVec4(0/255.f, 0/255.f, 0/255.f, 0.7f)),mz);  
			   
			   
			   
			   
			  }
   
              if (drawBox) {
					
              ImGui::GetForegroundDrawList()->AddRect({left, top}, {right, bottom},ImColor(255,255,255,255), {1}, 0, {0.9});    
			  }
               
              if(drawLine) {
             // ImGui::GetForegroundDrawList()->AddLine({px, 118}, {left-5, top - 61},ImColor(255,255,255,255), {0.9}); 
			 ImGui::GetForegroundDrawList()->AddLine({px, 118}, {middleX, top}, ImColor(255,255,255,255), 0.9);

			  }
			  
			  
			  
			  
			  
			}
			MaxPlayerCount = AimCount;
			PlayerCount++;
          }          
		}
	char extra[100];
    sprintf(extra, "%d",PlayerCount);
    ImGui::GetForegroundDrawList()->AddText({px-5, 100}, ImColor(225,255,255), extra); 
    
}


TextureInfo imageButton;
bool Speed,Magic,Up;
float view;
ImTextureID createTexturePNGFro(const unsigned char *buf,int len) {
    int w, h, n;
    stbi_uc *data = stbi_png_load_from_memory(buf, len, &w, &h, &n, 0);
    GLuint texture;
    glGenTextures(1, &texture);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    if (n == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    } else {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    }
    stbi_image_free(data);
    ImTextureID textureId = texture;
    return textureId;
}
bool getView;
bool IsBall = true;
bool my_window_focused = false;
bool isSetWindowPos = false;
bool isImageDown = false;
bool isAimDown = false;
bool isSetAim = false;
bool isSetSize = false;
int style_idx = 0;

ImVec2 suspensionPos;			// NOLINT
ImVec2 aimsuspensionPos;			// NOLINT
ImVec2 SaveWindowPos = {-520,-520}; //NOLINT

int guodu=150;
bool voice=true;
void 开启(){
                    if(voice==true)
                    IsBall = true;

                    while(	guodu<1350&&voice==true){
                    guodu=guodu+28;
                    usleep(25000);
                    }


}

/*
void tick()
{
	//Mem();
	
static bool ChildMenu1 = true;
static bool ChildMenu2 = false;
static bool ChildMenu3 = false;
static bool ChildMenu4 = false;
static int current_style = style;






        ImGuiIO& io = ImGui::GetIO();
        if (display == EGL_NO_DISPLAY)
        return;
        static ImVec4 clear_color = ImVec4(0, 0, 0, 0);
        ImGui_ImplOpenGL3_NewFrame();    
        ImGui_ImplAndroid_NewFrame(init_screen_x, init_screen_y);
        ImGui::NewFrame();
	
size_t length = (logoDataBase64.length() + 1) / 4 * 3;
unsigned char *data = base64_decode((unsigned char *)logoDataBase64.c_str());
imageButton.textureId = createTexturePNGFro(data, length);

	static int currentItem = 0;
	
	if (IsBall) {
      if (ImGui::Begin("", &IsBall, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoScrollbar)) 
    	   	if(guodu<910&&voice){
		    	guodu=guodu+28;
            }
            if(!voice){
		    	guodu=guodu-28;
            }
			if (!isSetSize||!voice) {
    			//int guodu = 150;
                ImGui::SetWindowSize({static_cast<float>(guodu), 850.0f});
				isSetSize = !(guodu<910);
			};

			my_window_focused = ImGui::IsWindowFocused();

			SaveWindowPos = ImGui::GetWindowPos();
			if (ImGui::BeginChild("菲", ImVec2(0, 0), false,  ImGuiWindowFlags_NavFlattened))
			{		
			auto Pos = ImGui::GetWindowPos();
			static float LogoSize = 75;
			//ImGui::Image(imageButton.textureId, ImVec2{LogoSize, LogoSize}, ImVec2{0, 0}, ImVec2{1, 1});
			ImGui::SameLine();
			//ImGui::Text(" Miku luv u xD");
                                     
            ImGui::SameLine();
              
            ImGui::Separator();
			 
            if(ImGui::Button(oxorany("Draw"),ImVec2(150,60))) {
            ChildMenu1 = true;
            ChildMenu2 = false;
            ChildMenu3 = false;
            ChildMenu4 = false;
           }
		   ImGui::SameLine();
           if(ImGui::Button(oxorany("Aim"),ImVec2(150,60))) {
            ChildMenu1 = false;
            ChildMenu2 = true;
            ChildMenu3 = false;
            ChildMenu4 = false;
        }
		ImGui::SameLine();
        if(ImGui::Button(oxorany("Memory[BAN]"),ImVec2(150,60))) {
            ChildMenu1 = false;
            ChildMenu2 = false;
            ChildMenu3 = true;
            ChildMenu4 = false;
        }
		ImGui::SameLine();
        if(ImGui::Button(oxorany("Hide Menu"),ImVec2(150,60)))
        {
            IsBall=false;
        }
        ImGui::SameLine();
		if(ImGui::Button(oxorany("Exit"),ImVec2(150,60))) {
              exit(0);
            }
		
       if (ChildMenu1) {                       
        ImGui::Checkbox("Line", &DrawIo[1]);
        ImGui::Checkbox("Box", &DrawIo[2]);
		ImGui::Checkbox("Distance", &DrawIo[4]);
		ImGui::Checkbox("Check Address Ignore Local[After Ignore Local Can Off]", &DrawIo[3]);
		ImGui::SliderInt("count", &countss,0,25);   
		//ImGui::SliderInt("ScreenHeight", &screenh,0,3000);   
	//	ImGui::SliderInt("ScreenWidth", &screenw,0,3000);   
		 
if (ImGui::BeginCombo("Select Your Address", currentItem < addressStrings.size() ? addressStrings[currentItem].c_str() : ""))
{
    bool itemSelected = false; // Biến đánh dấu xem một mục đã được chọn hay không
    for (int i = 0; i < addressStrings.size(); ++i)
    {
        bool isSelected = (selectedAddress == (long)std::stol(addressStrings[i], nullptr, 16));
        if (ImGui::Selectable(addressStrings[i].c_str(), isSelected))
        {
            if (currentItem != i) {
                currentItem = i;
                selectedAddress = (long)std::stol(addressStrings[i], nullptr, 16);
                itemSelected = true; // Đánh dấu rằng một mục đã được chọn
            }
        }

        if (isSelected)
        {
            ImGui::SetItemDefaultFocus();
        }
    }

    if (itemSelected == false && currentItem != -1) {
        // Reset item selection if no item is selected
        currentItem = -1; // Set currentItem to an invalid index
        selectedAddress = 0; // Reset selectedAddress to a default value
    }

    ImGui::EndCombo();
}






       // ImGui::Checkbox("HideScreenRecorder", &screenHide);    
      }
                   	
       if (ChildMenu2) {       	
        ImGui::Checkbox("AimbotTouch Simulation", &DrawIo[20]);
		ImGui::SameLine();
		ImGui::Checkbox("Control", &DrawIo[21]);
		ImGui::SameLine();
		ImGui::Checkbox("AutoAim", &DrawIo[25]);
		ImGui::SameLine();
      //  ImGui::RadioButton("开火自瞄", &pd,2);
        ImGui::SameLine();
		ImGui::Text("Postion");			
	    ImGui::RadioButton("A",&wz,0);
        ImGui::SameLine();
        ImGui::RadioButton("B",&wz,1);
        ImGui::SameLine();
        ImGui::RadioButton("C",&wz,2);               
	 
        ImGui::SliderFloat("Fov", &NumIo[3],10.0f,500.0f,"%.0f",1);     
	    ImGui::SliderFloat("RangeTouch", &NumIo[7],5.0f,600.0f,"%.0f",2);               
		ImGui::SliderFloat("Smooth", &NumIo[4],0.1f,50.0f,"%.2f",2);
        ImGui::SliderFloat("Speed", &NumIo[9],0.1f,200.0f,"%.1f",3);      
      }
       if(ChildMenu3){
			
	   ImGui::Checkbox("Speed", &Speed);
		if(Speed == true) {
        WriteAddress_DWORD(libbase+0x115a1e4, -476053503);
        WriteAddress_DWORD(libbase+0x115A1E8, -516948194);
        WriteAddress_DWORD(libbase+0x5136370, -476053503);
        WriteAddress_DWORD(libbase+0x5136374, -516948194);
	  }
        
       ImGui::Checkbox("Magic[LOBBY]", &Magic);
		if(Magic == true) {
        WriteAddress_FLOAT(libbase1+0x6346EC, 1);
       }
        ImGui::Checkbox("WideView", &getView);
        if(getView == true) {
		WriteAddress_FLOAT(libbase1+0x23D1D0, 210);
       }
	  
	   ImGui::Text("*RISK NOT SAFE");
                        
    }      
	   ImGui::Spacing();									    												    							}
                            
       
	
	

           if(guodu<=150){IsBall=false;}
              } else if(voice) {
                  if(guodu>150){
		    	   guodu=guodu-28;
                     }
                isSetSize=false;
	
		if (ImGui::Begin("##悬浮球", nullptr,ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoScrollbar |ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize))
		{
			if (!isSetWindowPos)
			{
				if (SaveWindowPos.x != -520 && SaveWindowPos.y != -520) 
				ImGui::SetWindowPos(SaveWindowPos);
				isSetWindowPos = true;
			}

			// 是否按住编辑等
			my_window_focused = ImGui::IsWindowFocused();
			if (ImGui::IsItemActive())
			{
				if (!isImageDown)
				{
					// 按下
					isImageDown = true;
					suspensionPos = ImGui::GetWindowPos();		
				}
			} else if (isImageDown) {
				// 未按下
				isImageDown = false;
				if (suspensionPos.x == ImGui::GetWindowPos().x && ImGui::GetWindowPos().y == suspensionPos.y)
					IsBall = !IsBall;
			}

			static float LogoSize = 100;

			ImGui::Image(imageButton.textureId, ImVec2{LogoSize, LogoSize}, ImVec2{0, 0}, ImVec2{1, 1});

			if (isSetWindowPos)
				SaveWindowPos = ImGui::GetWindowPos();
		}
		ImGui::End();
		
		if (IsBall) {
			if (ImGui::Begin("菲", &IsBall, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoCollapse))
    		{
				ImGui::SetWindowPos(SaveWindowPos);
			}
			ImGui::End();
		}
	}

	ImGui::End();
	
	
	
	
	
	
	
   	DrawPlayer();

    ImGui::Render();  
    glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
    glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    eglSwapBuffers(display, surface);
}
*/



void tick()
{
static bool show_ChildMenu1 = true;
static bool show_ChildMenu2 = false;
static bool show_ChildMenu3 = false;
static int currentItem = 0;
        ImGuiIO& io = ImGui::GetIO();
        if (display == EGL_NO_DISPLAY)
        return;
        static ImVec4 clear_color = ImVec4(0, 0, 0, 0);
        ImGui_ImplOpenGL3_NewFrame();    
        ImGui_ImplAndroid_NewFrame(init_screen_x, init_screen_y);
        ImGui::NewFrame();
		
		ImGui::Begin(oxorany("CODM EXTERNAL | TELEGRAM :@RAIYAN768")); 
		ImGui::SetWindowSize({790, 750}, ImGuiCond_Once); 
		static bool animate = true;	
        static float values[90] = {};
        static int values_offset = 0;
        static double refresh_time = 0.0;
        if (!animate || refresh_time == 0.0)
            refresh_time = ImGui::GetTime();
        while (refresh_time < ImGui::GetTime())
        {
            static float phase = 0.0f;
            values[values_offset] = cosf(phase);
            values_offset = (values_offset + 1) % IM_ARRAYSIZE(values);
            phase += 0.10f * values_offset;
            refresh_time += 3.0f / 60.0f;
        }
        {
            float average = 0.0f;
            for (int n = 0; n < IM_ARRAYSIZE(values); n++)
                average += values[n];
            average /= (float)IM_ARRAYSIZE(values);
            char overlay[32];
           
        }
		 if(ImGui::Button("DRAW",ImVec2(100,55)))
            {
                show_ChildMenu1 = true;
                show_ChildMenu2 = false;
                show_ChildMenu3 = false;
            }
            ImGui::SameLine();
            if(ImGui::Button("AIM",ImVec2(100,55)))
            {
                show_ChildMenu1 = false;
                show_ChildMenu2 = true;
                show_ChildMenu3 = false;
            }
            ImGui::SameLine();
            if(ImGui::Button("Exit",ImVec2(100,55)))
            {
                exit(0);
            }
          

                      
            
        if(show_ChildMenu1){       
        ImGui::Checkbox(O("Draw Line"), &drawLine);	
        ImGui::Checkbox(O("Draw Box"), &drawBox);    	
		ImGui::Checkbox(O("Draw Health"), &drawHealth);    	
		ImGui::Checkbox(O("Draw Distance"), &drawDistance);    
		ImGui::SliderFloat(O("DistanceEsp"), &disEsp,0,290,"%.2f",1);
    	/*ImGui::SliderFloat(O("Mem1"), &valuee,-1,5);
    	ImGui::SliderFloat(O("Mem2"), &valuee1,-1,5);
    	ImGui::SliderFloat(O("Mem3"), &valuee2,-5,290,"%.2f",1);
    	ImGui::SliderFloat(O("Mem4"), &valuee3,-5,290,"%.2f",1);
    	ImGui::SliderFloat(O("Mem5"), &valuee4,-5,290,"%.2f",1);
    	ImGui::SliderFloat(O("Mem6"), &valuee5,-5,290,"%.2f",1);
    	*/
		
}
	
        if(show_ChildMenu2){
		ImGui::Checkbox(O("AimTouch"), &DrawIo[20]);
	    ImGui::Checkbox(O("Touch"), &DrawIo[21]);
	    ImGui::SliderFloat(O("PosAim"), &pos,-1,3, "%.2f", 2); 
        ImGui::SliderFloat(O("Fov"), &NumIo[3],10.0f,500.0f,"%.0f",1);     
	    ImGui::SliderFloat(O("RangeTouch"), &NumIo[7],5.0f,600.0f,"%.0f",2);               
		ImGui::SliderFloat(O("Smooth"), &NumIo[4],0.1f,50.0f,"%.2f",2);
        ImGui::SliderFloat(O("Speed"), &NumIo[9],0.1f,200.0f,"%.1f",3);    
		ImGui::SliderFloat(O("DistanceAim"), &disAim,0,290,"%.2f",1);    
		
		ImGui::End();
		}
		
		/*if(show_ChildMenu3){
		ImGui::Checkbox(oxorany("Speed"), &Speed);
		if(Speed == true) {
        WriteAddress_DWORD(libbase+0x115a1e4, -476053503);
        WriteAddress_DWORD(libbase+0x115A1E8, -516948194);
        WriteAddress_DWORD(libbase+0x5136370, -476053503);
        WriteAddress_DWORD(libbase+0x5136374, -516948194);
	  }
        
       ImGui::Checkbox(oxorany("Magic[LOBBY]"), &Magic);
		if(Magic == true) {
        WriteAddress_FLOAT(libbase1+0x6346EC, 1);
       }
        ImGui::Checkbox(oxorany("WideView"), &getView);
        if(getView == true) {
		WriteAddress_FLOAT(libbase1+0x23D1D0, 210);
       }
	  
	   ImGui::Text(oxorany("*RISK NOT SAFE"));
                       
	ImGui::End();
	}*/

	
   	Draw();
    ImGui::Render();  
    glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
    glClearColor(clear_color.x * clear_color.w, clear_color.y * clear_color.w, clear_color.z * clear_color.w, clear_color.w);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    eglSwapBuffers(display, surface);
}







void shutdown()
{
    if (!g_Initialized) {
        return;
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplAndroid_Shutdown();
    ImGui::DestroyContext();
    if (display != EGL_NO_DISPLAY){
        eglMakeCurrent(display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (context != EGL_NO_CONTEXT){
            eglDestroyContext(display, context);
        }
        if (surface != EGL_NO_SURFACE){
            eglDestroySurface(display, surface);
        }
        eglTerminate(display);
    }
    display = EGL_NO_DISPLAY;
    context = EGL_NO_CONTEXT;
    surface = EGL_NO_SURFACE;
    ANativeWindow_release(native_window);
}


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