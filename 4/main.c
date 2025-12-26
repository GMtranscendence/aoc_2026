#include <windows.h>
#include <stdio.h>

typedef struct {
  INT x;
  INT y;
} Dims;

Dims DetermineGridDims(HANDLE hFile){
  UINT lenIndex = 0;
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  Dims gridDims;
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (tempBuffer[0] == '\r' || tempBuffer[0] == '\n') {
      SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
      break;
    }
    else {
      lenIndex++;
    }
  }
  gridDims.x = lenIndex;
  lenIndex = 0;

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }
    lenIndex++;
    SetFilePointer(hFile, gridDims.x+1, NULL, FILE_CURRENT);
  }
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  gridDims.y = lenIndex;
  return gridDims;
}

BOOL IsAccessibleRoll(Dims gridDims, BYTE array[gridDims.y][gridDims.x], INT currentY, INT currentX) {
  if (array[currentY][currentX] == '.') {
    return FALSE;
  }
  UINT rollCount = 0;
  INT offsetX, offsetY;
  for (INT i = -1; i <= 1; i++) {
    for (INT j = -1; j <= 1; j++) {
      offsetX = currentX + j;
      offsetY = currentY + i;
      if (i == 0 && j == 0) {
        continue;
      }
      else if (offsetX < 0 || offsetY < 0 || offsetX >= gridDims.x || offsetY >= gridDims.y) {
        continue;
      }
      else if (array[offsetY][offsetX] == '@' || array[offsetY][offsetX] == 'x') {
        rollCount += 1;
      }

      if (rollCount >= 4) {
        return FALSE;
      }
    }
  }
  array[currentY][currentX] = 'x'; 
  return TRUE;
}

UINT GetAccessibleRolls(Dims gridDims, BYTE array[gridDims.y][gridDims.x]) {
  UINT res = 0;
  for (INT i = 0; i < gridDims.y; i++) {
    for (INT j = 0; j < gridDims.x; j++) {
      if (IsAccessibleRoll(gridDims, array, i, j)) {
        res++;
      }
    }
  }
  return res;
}

VOID RemoveCurrentlyAccessibleRolls(Dims gridDims, BYTE array[gridDims.y][gridDims.x]) {
  for (INT i = 0; i < gridDims.y; i++) {
    for (INT j = 0; j < gridDims.x; j++) {
      if (array[i][j] == 'x') {
        array[i][j] = '.';
      }
    }
  }
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  DWORD bytesRead;
  UINT result = 0;
  UINT tempResult;
  Dims gridDims = DetermineGridDims(hFile);
  BYTE gridBuffer[gridDims.y][gridDims.x];
  UINT carReturnNewLineLen = 2;

  for (INT i = 0; i < gridDims.y; i++) {
    ReadFile(hFile, gridBuffer[i], gridDims.x, &bytesRead, NULL);
    SetFilePointer(hFile, carReturnNewLineLen, NULL, FILE_CURRENT);
  }
  tempResult = GetAccessibleRolls(gridDims, gridBuffer);
  while (tempResult) {
    result += tempResult;
    RemoveCurrentlyAccessibleRolls(gridDims, gridBuffer);
    tempResult = GetAccessibleRolls(gridDims, gridBuffer);
  }
  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %u\n", result);

  return 0;
}
