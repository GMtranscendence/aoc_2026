#include <windows.h>
#include <stdio.h>

typedef struct {
  ULONGLONG min;
  ULONGLONG max;
} Range;

UINT DetermineRangeCount(HANDLE hFile){
  UINT rangeCount = 0;
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (tempBuffer[0] == '\n') {
      rangeCount++;
      ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
      if (tempBuffer[0] == '\r') {
        SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
        return rangeCount;
      }
    }
  }
}

Range ReadRange(HANDLE hFile){
  BOOL isFirstNum = TRUE;
  Range currRange;
  currRange.min = 0;
  currRange.max = 0;

  BYTE buff[1];
  DWORD bytesRead;
  ReadFile(hFile, buff, 1, &bytesRead, NULL);
  while(buff[0] != '-') {
    currRange.min = currRange.min * 10 + buff[0] - '0';
    ReadFile(hFile, buff, 1, &bytesRead, NULL);
  }
  ReadFile(hFile, buff, 1, &bytesRead, NULL);
  while(buff[0] != '\r') {
    currRange.max = currRange.max * 10 + buff[0] - '0';
    ReadFile(hFile, buff, 1, &bytesRead, NULL);
  }
  UINT newLineLen = 1;
  SetFilePointer(hFile, newLineLen, NULL, FILE_CURRENT);

  return currRange;
}

ULONGLONG ReadNumber(HANDLE hFile){
  ULONGLONG num = 0;
  BYTE buff[1];
  DWORD bytesRead;
  ReadFile(hFile, buff, 1, &bytesRead, NULL);
  while(buff[0] != '\r') {
    num = num * 10 + buff[0] - '0';
    ReadFile(hFile, buff, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      return 0;
    }
  }
  UINT newLineLen = 1;
  SetFilePointer(hFile, newLineLen, NULL, FILE_CURRENT);

  return num;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  DWORD bytesRead;
  UINT result = 0;
  UINT rangeCount = DetermineRangeCount(hFile);
  Range ranges[rangeCount];
  UINT carReturnNewLineLen = 2;
  ULONGLONG currNumber;

  for (INT i = 0; i < rangeCount; i++) {
    ranges[i] = ReadRange(hFile);
  }

  SetFilePointer(hFile, carReturnNewLineLen, NULL, FILE_CURRENT);
  currNumber = ReadNumber(hFile);
  while(currNumber) {
    for (INT i = 0; i < rangeCount; i++) {
      if (currNumber > ranges[i].min && currNumber < ranges[i].max) {
        result++;
        break;
      }
    }
    currNumber = ReadNumber(hFile);
  }
  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %u\n", result);

  return 0;
}
