// OpenGUI.h
// This file contains functions that open specific GUI windows.

#ifndef OPENGUI_H
#define OPENGUI_H

#include <windows.h>
#include <commdlg.h>

#define MAX_INPUT_LEN 256

char g_userInput[MAX_INPUT_LEN] = {0};

/*
Store file name into file_name
Return value:
    -1: Failure
    0: Success
*/
int ShowOpenFileDialog(char *file_name);
/*
Store file name into file_name
Return value:
    -1: Failure
    0: Success
*/
int ShowSaveFileDialog(char *file_name);

int ShowOpenFileDialog(char *file_name)
{
    OPENFILENAME ofn; // common dialog box structure
    HANDLE hf;        // file handle

    // Initialize OPENFILENAME
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = file_name;
    ofn.lpstrFile[0] = '\0';
    ofn.nMaxFile = sizeof(char) * 260;
    ofn.lpstrFilter = "All\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    // Display the Open dialog box.
    if (GetOpenFileName(&ofn) == 0)
    {
        return -1;
    }
    return 0;
}

int ShowSaveFileDialog(char *file_name)
{
    OPENFILENAME ofn; // common dialog box structure
    HANDLE hf;        // file handle

    // Initialize OPENFILENAME
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = NULL;
    ofn.lpstrFile = file_name;
    ofn.lpstrFile[0] = '\0';
    ofn.nMaxFile = sizeof(char) * 260;
    ofn.lpstrFilter = "All\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.lpstrFileTitle = NULL;
    ofn.nMaxFileTitle = 0;
    ofn.lpstrInitialDir = NULL;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;

    // Display the Open dialog box.
    if (GetSaveFileName(&ofn) == 0)
    {
        return -1;
    }
    return 0;
}

#endif