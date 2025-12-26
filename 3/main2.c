#include <windows.h>
#include <stdio.h>

UINT DetermineBankLen(HANDLE hFile){
  UINT lenIndex = 0;
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (tempBuffer[0] == '\r' || tempBuffer[0] == '\n') {
      SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
      return lenIndex;
    }
    else {
      lenIndex++;
    }
  }
}

ULONGLONG GetHighestJoltage(PBYTE bankBuffer, UINT bankLen){
  UINT highestJoltageDigit = 0;
  INT joltageLen = 12;
  INT startIndex = 0;
  INT endIndex = bankLen - joltageLen + 1;
  ULONGLONG highestJoltage = 0;
  for (INT i = 0; i < joltageLen; i++) {
    for (INT j = startIndex; j < endIndex; j++) {
      if (bankBuffer[j] - '0' > highestJoltageDigit) {
        highestJoltageDigit = bankBuffer[j] - '0';
        startIndex = j;
      }
      if (highestJoltageDigit == 9) {
        break;
      }
    }
    startIndex += 1;
    endIndex += 1;
    highestJoltage = highestJoltage * 10 + highestJoltageDigit;
    highestJoltageDigit = 0;
  }

  printf("high %I64u\n", highestJoltage);
  return highestJoltage;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  ULONGLONG result = 0;
  UINT bankLen = DetermineBankLen(hFile);
  BYTE bankBuffer[bankLen];
  UINT carReturnNewLineLen = 2;

  while (TRUE) {
    ReadFile(hFile, bankBuffer, bankLen, &bytesRead, NULL);
    if (bytesRead == 0) {
      // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
      printf("res %I64u\n", result);
      break;
    }
    result += GetHighestJoltage(bankBuffer, bankLen);
    
    SetFilePointer(hFile, carReturnNewLineLen, NULL, FILE_CURRENT);
  }

  return 0;
}
