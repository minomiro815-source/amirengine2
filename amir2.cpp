#include <windows.h>
#include <commdlg.h>
#include <fstream>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;


std::string imagePath="";
std::string playerPath="";



void SelectFile(
HWND hwnd,
std::string &result)
{
    char file[260]={0};


    OPENFILENAMEA ofn={};

    ofn.lStructSize=sizeof(ofn);
    ofn.hwndOwner=hwnd;
    ofn.lpstrFile=file;
    ofn.nMaxFile=260;

    ofn.lpstrFilter=
    "Images\0*.png;*.jpg;*.bmp\0";


    if(GetOpenFileNameA(&ofn))
    {
        result=file;
    }
}




LRESULT CALLBACK Proc(
HWND hwnd,
UINT msg,
WPARAM wParam,
LPARAM lParam)
{


switch(msg)
{


case WM_COMMAND:


// إضافة صورة عادية
if(LOWORD(wParam)==1)
{
    SelectFile(
    hwnd,
    imagePath);


    MessageBoxA(
    hwnd,
    "Image Added",
    "Amir Engine",
    MB_OK);
}




// إضافة لاعب
if(LOWORD(wParam)==2)
{

    SelectFile(
    hwnd,
    playerPath);


    MessageBoxA(
    hwnd,
    "Player Added",
    "Amir Engine",
    MB_OK);

}





// حفظ
if(LOWORD(wParam)==3)
{

    fs::create_directories(
    "C:\\amir");


    std::ofstream out(
    "C:\\amir\\game.amir");


    out<<"image="
       <<imagePath<<"\n";


    out<<"player="
       <<playerPath<<"\n";


    out<<"player_x=100\n";
    out<<"player_y=100\n";
    out<<"speed=5\n";


    out.close();



    MessageBoxA(
    hwnd,
    "Saved:\nC:\\amir\\game.amir",
    "Amir Engine",
    MB_OK);

}


break;



case WM_DESTROY:

PostQuitMessage(0);

break;


}



return DefWindowProcA(
hwnd,msg,wParam,lParam);

}





int WINAPI WinMain(
HINSTANCE h,
HINSTANCE,
LPSTR,
int)
{


WNDCLASSA wc={};


wc.lpfnWndProc=Proc;
wc.hInstance=h;
wc.lpszClassName="AmirEngine";


RegisterClassA(&wc);




HWND win =
CreateWindowA(
"AmirEngine",
"Amir 2D Engine",
WS_OVERLAPPEDWINDOW,
100,100,
800,500,
0,0,h,0);





CreateWindowA(
"BUTTON",
"Add Image",
WS_VISIBLE|WS_CHILD,
20,20,
120,40,
win,
(HMENU)1,
h,0);




CreateWindowA(
"BUTTON",
"Add Player",
WS_VISIBLE|WS_CHILD,
160,20,
120,40,
win,
(HMENU)2,
h,0);




CreateWindowA(
"BUTTON",
"SAVE",
WS_VISIBLE|WS_CHILD,
300,20,
120,40,
win,
(HMENU)3,
h,0);





ShowWindow(
win,
SW_SHOW);




MSG msg={};


while(GetMessageA(
&msg,0,0,0))
{

TranslateMessage(&msg);
DispatchMessageA(&msg);

}



return 0;
}