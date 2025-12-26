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

BOOL IsNumberInRange(ULONGLONG num, Range* range) {
  if (num >= range->min && num <= range->max) {
    return TRUE;
  }
  return FALSE;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  DWORD bytesRead;
  ULONGLONG result = 0;
  UINT rangeCount = DetermineRangeCount(hFile);
  Range ranges[rangeCount];
  UINT carReturnNewLineLen = 2;
  ULONGLONG currNumber;

  for (INT i = 0; i < rangeCount; i++) {
    ranges[i] = ReadRange(hFile);
  }

  Range *leftRange, *rightRange;

  for (INT i = 0; i < rangeCount - 1; i++) {
    leftRange = &ranges[i];
    if (leftRange->min == 0 && leftRange->max == 0) {
      continue;
    } 
    for (INT j = i + 1; j < rangeCount; j++) {
      rightRange = &ranges[j];
      if (rightRange->min == 0 && rightRange->max == 0) {
        continue;
      }

      if (IsNumberInRange(leftRange->min, rightRange) && IsNumberInRange(leftRange->max, rightRange)) {
        leftRange->min=0;
        leftRange->max=0;
        break;
      }
      else if (IsNumberInRange(rightRange->min, leftRange) && IsNumberInRange(rightRange->max, leftRange)) {
        rightRange->min = leftRange->min;
        rightRange->max = leftRange->max;
        leftRange->min=0;
        leftRange->max=0;
        break;
      }
      else if (IsNumberInRange(leftRange->min, rightRange)) {
        rightRange->max=leftRange->max;
        leftRange->min=0;
        leftRange->max=0;
        break;
      }
      else if (IsNumberInRange(leftRange->max, rightRange)) {
        rightRange->min = leftRange->min;
        leftRange->min=0;
        leftRange->max=0;
        break;
      }
    }
  }
  for (INT i = 0; i < rangeCount; i++) {
    if (ranges[i].min == 0 && ranges[i].max == 0){
      continue;
    }
    result += ranges[i].max - ranges[i].min + 1;
  }
  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64u\n", result);

  return 0;
}
