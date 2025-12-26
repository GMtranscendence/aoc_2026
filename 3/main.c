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

UINT GetHighestJoltage(PBYTE bankBuffer, UINT bankLen){
  UINT highestMajor = bankBuffer[0] - '0';
  INT minorIndex = 0;
  for (INT i = 1; i < bankLen-1; i++) {
    if (bankBuffer[i] - '0' > highestMajor) {
      highestMajor = bankBuffer[i] - '0';
      minorIndex = i;
    }
    if (highestMajor == 9) {
      break;
    }
  }

  UINT highestMinor = bankBuffer[minorIndex+1] - '0';
  for (INT i = minorIndex+2; i < bankLen; i++) {
    if (bankBuffer[i] -'0' > highestMinor) {
      highestMinor = bankBuffer[i] - '0';
    }
    if (highestMinor == 9) {
      break;
    }
  }
  return highestMajor*10+highestMinor;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  UINT result = 0;
  UINT bankLen = DetermineBankLen(hFile);
  BYTE bankBuffer[bankLen];
  UINT carReturnNewLineLen = 2;

  while (TRUE) {
    ReadFile(hFile, bankBuffer, bankLen, &bytesRead, NULL);
    if (bytesRead == 0) {
      // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
      printf("res %u\n", result);
      break;
    }
    result += GetHighestJoltage(bankBuffer, bankLen);
    
    SetFilePointer(hFile, carReturnNewLineLen, NULL, FILE_CURRENT);
  }

  return 0;
}
