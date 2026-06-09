#include <windows.h>
#include <gdiplus.h>
#include <fstream>
#include <string>

#pragma comment(lib,"gdiplus.lib")

using namespace Gdiplus;


int playerX=100;
int playerY=100;
int speed=5;

std::wstring playerImage;



void DrawGame(HWND hwnd, HDC hdc)
{

RECT r;
GetClientRect(hwnd,&r);


// Buffer
HDC buffer =
CreateCompatibleDC(hdc);


HBITMAP back =
CreateCompatibleBitmap(
hdc,
r.right,
r.bottom);


SelectObject(
buffer,
back);



// خلفية بيضاء
FillRect(
buffer,
&r,
(HBRUSH)GetStockObject(WHITE_BRUSH));



// رسم اللاعب
if(!playerImage.empty())
{

Graphics g(buffer);


Image img(
playerImage.c_str());


g.DrawImage(
&img,
playerX,
playerY,
100,
100);

}




// عرض كامل مرة واحدة
BitBlt(
hdc,
0,
0,
r.right,
r.bottom,
buffer,
0,
0,
SRCCOPY);



DeleteObject(back);
DeleteDC(buffer);

}





LRESULT CALLBACK Proc(
HWND hwnd,
UINT msg,
WPARAM wParam,
LPARAM lParam)
{


switch(msg)
{


case WM_PAINT:
{
PAINTSTRUCT ps;

HDC hdc =
BeginPaint(hwnd,&ps);


DrawGame(
hwnd,
hdc);


EndPaint(
hwnd,
&ps);

}
break;



case WM_DESTROY:

PostQuitMessage(0);

break;


}


return DefWindowProcW(
hwnd,msg,wParam,lParam);

}






int WINAPI WinMain(
HINSTANCE h,
HINSTANCE,
LPSTR cmd,
int)
{


GdiplusStartupInput gd;
ULONG_PTR token;


GdiplusStartup(
&token,
&gd,
NULL);




// قراءة game.amir
std::ifstream file(cmd);

std::string line;


while(getline(file,line))
{

if(line.find("player=")==0)
{

std::string p =
line.substr(7);


playerImage =
std::wstring(
p.begin(),
p.end());

}



if(line.find("player_x=")==0)
playerX =
std::stoi(line.substr(9));



if(line.find("player_y=")==0)
playerY =
std::stoi(line.substr(9));



if(line.find("speed=")==0)
speed =
std::stoi(line.substr(6));

}


file.close();





WNDCLASSW wc={};

wc.lpfnWndProc=Proc;
wc.hInstance=h;
wc.lpszClassName=L"Macnot";


RegisterClassW(&wc);



HWND win =
CreateWindowW(
L"Macnot",
L"Macnot Game",
WS_OVERLAPPEDWINDOW,
100,
100,
800,
600,
0,
0,
h,
0);



ShowWindow(
win,
SW_SHOW);





MSG msg={};



while(true)
{


while(PeekMessageW(
&msg,
0,
0,
0,
PM_REMOVE))
{

if(msg.message==WM_QUIT)
return 0;


TranslateMessage(&msg);
DispatchMessageW(&msg);

}



// التحكم
if(GetAsyncKeyState('D')&0x8000)
playerX+=speed;


if(GetAsyncKeyState('A')&0x8000)
playerX-=speed;


if(GetAsyncKeyState('W')&0x8000)
playerY-=speed;


if(GetAsyncKeyState('S')&0x8000)
playerY+=speed;



InvalidateRect(
win,
NULL,
FALSE);


Sleep(16);

}



GdiplusShutdown(token);

return 0;
}