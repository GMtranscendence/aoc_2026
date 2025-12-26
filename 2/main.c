#include <windows.h>
#include <stdio.h>

INT GetNumLen(ULONGLONG num) {
  INT number_of_digits = 0;
  do {
     number_of_digits++; 
     num /= 10;
  } while (num);
  return number_of_digits;
}

ULONGLONG Pow(INT num, INT power) {
  for (INT i = 1; i < power; i++) {
    num *= 10;
  }
  return (ULONGLONG)num;
}

ULONGLONG CalculateInvalidIDsInRange(ULONGLONG firstNum, ULONGLONG secondNum) {
  ULONGLONG result = 0;
  INT numLen;
  ULONGLONG divider;
  for (ULONGLONG i = firstNum; i <= secondNum; i++){
    numLen = GetNumLen(i);
    if (numLen % 2 != 0){
      continue;
    }

    divider = Pow(10, numLen/2);
    if (i/divider == i%divider){
      result += i;
    }
  }
  return result;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  ULONGLONG firstNum = 0;
  ULONGLONG secondNum = 0;
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  ULONGLONG result = 0;
  BOOL isFirstNum = TRUE;

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      result += CalculateInvalidIDsInRange(firstNum, secondNum);
      // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
      printf("res %I64u\n", result);
      break;
    }
    else if (tempBuffer[0] == '-') {
      isFirstNum = FALSE;
    }
    else if (tempBuffer[0] == ',') {
      result += CalculateInvalidIDsInRange(firstNum, secondNum);
      firstNum = 0;
      secondNum = 0;
      isFirstNum = TRUE;
    }
    else{
      if (isFirstNum){
        firstNum = firstNum * 10 + tempBuffer[0] - '0'; 
      }
      else {
        secondNum = secondNum * 10 + tempBuffer[0] - '0'; 
      }
    }
  }
  return 0;
}
