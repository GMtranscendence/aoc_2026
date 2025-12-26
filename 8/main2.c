#include <windows.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

typedef struct {
  DWORD x;
  DWORD y;
  DWORD z;
  DWORD circuitID;
} Point;

typedef struct {
  FLOAT distance;
  DWORD box1Index;
  DWORD box2Index;
} PointDistance;

#define NUMBER_OF_PAIRS 1000


DWORD DetermineDims(HANDLE hFile){
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  DWORD y = 0;

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }
    if (tempBuffer[0] == '\r') {
      y++;
    }
  }
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  return y;
}

VOID ReadPoints(HANDLE hFile, DWORD len, Point buff[len]) {
  DWORD bytesRead;
  DWORD coordinateIndex = 0;
  BYTE tempBuffer[1];
  Point point = {0};

  for (DWORD i = 0; i < len; i++) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }
    while (tempBuffer[0] != '\r') {
      if (tempBuffer[0] == ',') {
        coordinateIndex++;
      }
      else if (coordinateIndex == 0) {
        point.x = point.x * 10 + tempBuffer[0] - '0';
      }
      else if (coordinateIndex == 1) {
        point.y = point.y * 10 + tempBuffer[0] - '0';
      }
      else if (coordinateIndex == 2) {
        point.z = point.z * 10 + tempBuffer[0] - '0';
      }
      ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    }
    coordinateIndex = 0;
    buff[i] = point;
    point.x = 0;
    point.y = 0;
    point.z = 0;
    SetFilePointer(hFile, 1, NULL, FILE_CURRENT);
  }
}

ULONGLONG Calculate(DWORD len, Point buff[len]) {
  DWORD currID;
  DWORD boxesInCircuit[len];
  for (DWORD i = 0; i < len; i++) {
    boxesInCircuit[i] = 0;
  }
  for (DWORD i = 0; i < len; i++) {
    currID = buff[i].circuitID;
    if (currID != 0) {
      boxesInCircuit[currID]++;
    }
  }
  DWORD max3 = 0, max2 = 0, max1 = 0;
  for (DWORD i = 0; i < len; i++) {
    if (boxesInCircuit[i] > max3) {
      max1 = max2;
      max2 = max3;
      max3 = boxesInCircuit[i];
    }
    else if (boxesInCircuit[i] > max2) {
      max1 = max2;
      max2 = boxesInCircuit[i];
    }
    else if (boxesInCircuit[i] > max1) {
      max1 = boxesInCircuit[i];
    }
  }
  
  return (ULONGLONG)max1 * (ULONGLONG)max2 * (ULONGLONG)max3;
}

VOID CalculateAllDistances(DWORD pointNum, Point points[pointNum], PointDistance *distances) {
  DWORD distanceIndex = 0;
  PointDistance pointDistance = {0};
  FLOAT dx, dy, dz;
  for (DWORD i = 0; i < pointNum - 1; i++) {
    for (DWORD j = i + 1; j < pointNum; j++) {
      // not gonna implement math functions here, dont care
      pointDistance.box1Index = i;
      pointDistance.box2Index = j;
      dx = (FLOAT)points[i].x - (FLOAT)points[j].x;
      dy = (FLOAT)points[i].y - (FLOAT)points[j].y;
      dz = (FLOAT)points[i].z - (FLOAT)points[j].z;
      pointDistance.distance = sqrt(dx*dx + dy*dy + dz*dz);
      distances[distanceIndex++] = pointDistance;
    }
  }
}
INT CompareByDistance(const void* a, const void* b) {
    const PointDistance* p1 = (const PointDistance*)a;
    const PointDistance* p2 = (const PointDistance*)b;

    if (p1->distance < p2->distance) return -1;
    if (p1->distance > p2->distance) return 1;
    return 0;
}


VOID ReplaceCircuitID(DWORD toID, DWORD fromID, DWORD numOfPairs, PointDistance *distances, DWORD pointsLen, Point points[pointsLen]) {
  for (DWORD i = 0; i < numOfPairs; i++) {
    if (points[distances[i].box1Index].circuitID == fromID) {
      points[distances[i].box1Index].circuitID = toID;
    }
    if (points[distances[i].box2Index].circuitID == fromID) {
      points[distances[i].box2Index].circuitID = toID;
    }
  }
}

BOOL AreAllConnected(DWORD len, Point buff[len]) {
  DWORD firstCircuitID = buff[0].circuitID;
  for (DWORD i = 1; i < len; i++) {
    if (firstCircuitID != buff[i].circuitID) {
      return FALSE;
    }
  }
  return TRUE;
}

ULONGLONG ConnectAllBoxes(DWORD numOfPairs, PointDistance *distances, DWORD pointsLen, Point points[pointsLen]) {
  DWORD uniqueCircuitID = 1;
  DWORD box1CircuitID, box2CircuitID;
  DWORD box1Index, box2Index;
  for (DWORD i = 0; i < numOfPairs; i++) {
    box1Index = distances[i].box1Index;
    box2Index = distances[i].box2Index;
    box1CircuitID = points[box1Index].circuitID;
    box2CircuitID = points[box2Index].circuitID;
    if (box1CircuitID == 0 && box2CircuitID == 0) {
      points[box1Index].circuitID = uniqueCircuitID;
      points[box2Index].circuitID = uniqueCircuitID;
      uniqueCircuitID++;
      continue;
    }
    else if (box1CircuitID == box2CircuitID) {
      continue;
    }
    else if (box1CircuitID == 0) {
      points[box1Index].circuitID = points[box2Index].circuitID;
    }
    else if (box2CircuitID == 0) {
      points[box2Index].circuitID = points[box1Index].circuitID;
    }
    else {
      ReplaceCircuitID(box1CircuitID, box2CircuitID, numOfPairs, distances, pointsLen, points);
    }

    if (AreAllConnected(pointsLen, points)) {
      return (ULONGLONG)points[box1Index].x * (ULONGLONG)points[box2Index].x;
    }
  }
  return 0;
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  ULONGLONG result;
  DWORD len = DetermineDims(hFile);
  Point buff[len];
  DWORD numberOfAllDistances = (len*(len-1))/2;
  SIZE_T bytes = numberOfAllDistances * sizeof(PointDistance);
  PointDistance *pointDistances = (PointDistance*)HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, bytes);

  ReadPoints(hFile, len, buff);
  CalculateAllDistances(len, buff, pointDistances);
  // no shame when bubblesort is not enough
  qsort(pointDistances, (size_t)numberOfAllDistances, sizeof(PointDistance), CompareByDistance);
  result = ConnectAllBoxes(numberOfAllDistances, pointDistances, len, buff);

  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64u\n", result);
  HeapFree(GetProcessHeap(), 0, pointDistances);
  CloseHandle(hFile);
  return 0;
}
