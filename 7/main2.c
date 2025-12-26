#include <windows.h>
#include <stdio.h>

typedef struct {
  DWORD x;
  DWORD y;
} Dims;


Dims DetermineDims(HANDLE hFile, DWORD fileSize){
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  Dims dims = {0};

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (tempBuffer[0] == '\r') {
      break;
    }
    else {
      dims.x++;
    }
  }
  dims.y = fileSize / (dims.x+2);
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  return dims;
}

VOID ReadGrid(HANDLE hFile, DWORD y, DWORD x, BYTE buff[y][x]) {
  BYTE tempBuffer[x]; 
  DWORD bytesRead;

  for (DWORD i = 0; i < y; i++) {
    ReadFile(hFile, tempBuffer, x, &bytesRead, NULL);
    for (DWORD j = 0; j < x; j++) {
      buff[i][j] = tempBuffer[j];
    }
    SetFilePointer(hFile, 2, NULL, FILE_CURRENT);
  }
}

ULONGLONG GetStartingIndex(DWORD x, BYTE buff[x]){
  while (buff[--x] != 'S') continue; 
  return (ULONGLONG)x;
}

ULONGLONG Calculate(DWORD y, DWORD x, BYTE buff[y][x]) {
  ULONGLONG activePathIndex = GetStartingIndex(x, buff[0]);
  ULONGLONG res = 1; //this time we start with a valid path
  ULONGLONG activePaths[x];
  ZeroMemory(activePaths, sizeof(activePaths));
  activePaths[activePathIndex] = 1;
  for (DWORD i = 0; i < y; i++) {
    for (DWORD j = 0; j < x; j++) {
      if (activePaths[j]){
        if (buff[i][j] == '^') {
          res += activePaths[j];
          if (j > 0) {
            activePaths[j-1] += activePaths[j];
          }
          if (j < x-1) {
            activePaths[j+1] += activePaths[j];
          }
          activePaths[j] = 0;
        } 
      }
    }
  }
  return res;
}

VOID PrintGrid(DWORD y, DWORD x, BYTE buff[y][x]) {
  for (DWORD i = 0; i < y; i++) {
    for (DWORD j = 0; j < x; j++) {
      printf("%c", buff[i][j]);
    }
    printf("\n");
  }
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  ULONGLONG result;
  DWORD fileSizeLow = GetFileSize(hFile, NULL);
  Dims dims = DetermineDims(hFile, fileSizeLow);
  BYTE buff[dims.y][dims.x];

  ReadGrid(hFile, dims.y, dims.x, buff);
  PrintGrid(dims.y, dims.x, buff);
  result = Calculate(dims.y, dims.x, buff);

  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64u\n", result);
  return 0;
}
