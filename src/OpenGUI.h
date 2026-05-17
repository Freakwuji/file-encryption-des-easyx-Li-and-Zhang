#ifndef _OPENGUI_H_
#define _OPENGUI_H_
#include <windows.h>
#include <commdlg.h> // 包含GetOpenFileName函数的声明

#define BUFFER_SIZE 260 // 缓冲区大小，足以容纳MAX_PATH定义的路径

char* GetFlies(void) 
{
    OPENFILENAME ofn;       // common dialog box structure
    char szFile[BUFFER_SIZE]; // buffer for file name

    // Initialize OPENFILENAME
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = szFile;
    ofn.lpstrFile[0] = '\0';
    ofn.nMaxFile = BUFFER_SIZE;
    ofn.lpstrFilter = "All\0*.*\0Text\0*.TXT\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    GetOpenFileName(&ofn);

    // if (GetOpenFileName(&ofn) == TRUE) 
    // {
    //     // User selected a file.
    //     MessageBox(NULL, szFile, "Selected File", MB_OK);
    // } 
    // else 
    // {
    //     // User cancelled or an error occurred.
    //     MessageBox(NULL, "No file selected.", "Error", MB_OK | MB_ICONERROR);
    // }
    
    return ofn.lpstrFile;
}
#endif