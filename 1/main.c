#include <windows.h>
#include <stdio.h>

INT Wrap(INT currentValue, INT shiftValue, BOOL isAdding, INT* result) {
  INT min = 0;
  INT max = 100;

  if (isAdding) 
    currentValue += shiftValue;
  else 
    currentValue -= shiftValue; 

  if (currentValue >= max) {
    (*result) += currentValue/max;
    currentValue = (currentValue % max);
  }
  else if (currentValue <= min) {
    INT multiplier = (-currentValue)/max + 1;
    (*result) += multiplier;
    if (currentValue + shiftValue == 0)
      (*result)--;
    currentValue += max * multiplier;
  }
  if (currentValue == 100){
    currentValue = 0;
  }

  return currentValue;
}

INT HandleShiftCode(INT currentValue, PBYTE shiftCode, INT *result) {
  BOOL isAdding;
  INT index = 0;

  if (shiftCode[index] == 'R')
    isAdding = TRUE;
  else 
    isAdding = FALSE;

  CHAR currentChar = shiftCode[++index];
  INT shiftValue = 0;
  while (currentChar != '\r') {
    shiftValue = shiftValue * 10 + currentChar - '0';
    currentChar = shiftCode[++index];
  }
  return Wrap(currentValue, shiftValue, isAdding, result);
}

INT main() {
  INT currentValue = 50;

  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  BYTE currentShiftBuffer[10];
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  INT result = 0;
  INT currentShiftBufferIndex = 0;
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
      printf("%d\n", result);
      break;
    }
    currentShiftBuffer[currentShiftBufferIndex] = tempBuffer[0];
    if (tempBuffer[0] == '\n') {
      currentValue = HandleShiftCode(currentValue, currentShiftBuffer, &result);
      currentShiftBufferIndex = 0;
    }
    else {
      currentShiftBufferIndex++;
    }

  }
  return 0;
}
