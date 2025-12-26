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

BOOL IsInvalidIDEven(ULONGLONG id, INT numLen){
  BOOL isInvalidID = FALSE;
  ULONGLONG outerDivider = 10;
  ULONGLONG innerDivider;
  ULONGLONG capturingGroup;
  ULONGLONG comparisonGroup;
  ULONGLONG tempCapturingGroup;
  INT capturingGroupLen;

  for (INT i = 1; i <= numLen / 2; i++){ // 1-3
    capturingGroup = id % outerDivider;
    capturingGroupLen = GetNumLen(capturingGroup);
    if (numLen % capturingGroupLen != 0) {
      outerDivider *= 10;
      continue;
    }
    tempCapturingGroup = capturingGroup;
    innerDivider = outerDivider * outerDivider;
    for (INT j = 1; j <= (numLen / capturingGroupLen - 1); j++){
      comparisonGroup = id % innerDivider;
      tempCapturingGroup = tempCapturingGroup * outerDivider + capturingGroup;
      innerDivider *= outerDivider;
      if (tempCapturingGroup != comparisonGroup){
        isInvalidID = FALSE;
        break;
      }
      else {
        isInvalidID = TRUE;
      }
    }

    if (isInvalidID) {
      return TRUE;
    }

    outerDivider *= 10;
  }
  return FALSE;
}

BOOL IsInvalidIDOdd(ULONGLONG id, INT numLen){
  BOOL isInvalidID = FALSE;
  ULONGLONG outerDivider = 10;
  ULONGLONG innerDivider;
  ULONGLONG capturingGroup;
  ULONGLONG tempCapturingGroup = capturingGroup;
  ULONGLONG comparisonGroup;
  INT capturingGroupLen;
  capturingGroup = id % outerDivider;
  capturingGroupLen = GetNumLen(capturingGroup);

  while (capturingGroupLen <= numLen / 2) {
    capturingGroup = id % outerDivider;
    capturingGroupLen = GetNumLen(capturingGroup);
    if (numLen % capturingGroupLen != 0) {
      outerDivider *= 100;
      continue;
    }
    tempCapturingGroup = capturingGroup;
    innerDivider = outerDivider * outerDivider;
    for (INT j = 1; j <= (numLen / capturingGroupLen) - 1; j++){
      comparisonGroup = id % innerDivider;
      tempCapturingGroup = tempCapturingGroup * outerDivider + capturingGroup;
      innerDivider *= outerDivider;
      if (tempCapturingGroup != comparisonGroup){
        isInvalidID = FALSE;
        break;
      }
      else {
        isInvalidID = TRUE;
      }
    }

    if (isInvalidID) {
      return TRUE;
    }

    outerDivider *= 100;
  }
  return FALSE;
}

BOOL IsInvalidID(ULONGLONG id, INT numLen) {
  if (numLen % 2 == 0) {
    return IsInvalidIDEven(id, numLen);
  }
  else {
    return IsInvalidIDOdd(id, numLen);
  }
}

ULONGLONG CalculateInvalidIDsInRange(ULONGLONG firstNum, ULONGLONG secondNum) {
  ULONGLONG result = 0;
  INT numLen;
  for (ULONGLONG i = firstNum; i <= secondNum; i++){
    numLen = GetNumLen(i);
    if (numLen < 2){
      continue;
    }

    if (IsInvalidID(i, numLen)){
      result += i;
      printf("invalid ID: %I64u\n", i);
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
    if (tempBuffer[0] == '\r' || bytesRead == 0) {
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
