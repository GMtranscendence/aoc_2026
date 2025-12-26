#include <windows.h>
#include <stdio.h>

typedef struct {
  INT x;
  INT y;
} Point;

typedef struct {
  Point point1;
  Point point2;
} Edge;

INT DetermineFileDims(HANDLE hFile){
  BYTE tempBuffer[1]; 
  DWORD bytesRead;
  INT x = 0;

  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      x++;
      break;
    }
    if (tempBuffer[0] == '\r') {
      x++;
    }
  }
  SetFilePointer(hFile, 0, NULL, FILE_BEGIN);
  return x;
}

VOID ReadPoints(HANDLE hFile, INT len, INT buff[len][2]) {
  INT i = 0, j = 0;
  DWORD bytesRead;
  BYTE tempBuffer[1];
  while (TRUE) {
    ReadFile(hFile, tempBuffer, 1, &bytesRead, NULL);
    if (bytesRead == 0) {
      break;
    }
    if (tempBuffer[0] == ',') {
      i++;
    }
    else if (tempBuffer[0] == '\r') {
      i--;
      j++;
    }
    else if (tempBuffer[0] >= '0' && tempBuffer[0] <= '9') {
      buff[j][i] = buff[j][i] * 10 + tempBuffer[0] - '0';
    }
  }
}

INT Abs(INT num) {
  if (num < 0) return -num;
  return num;
}

BOOL IsValidAreaH(INT len, Point point1, Point point2, Edge vEdges[len]) {
  Point lowerPoint, higherPoint;
  INT lowerYCoord, higherYCoord, x;
  if (point1.x < point2.x) {
    lowerPoint = point1; 
    higherPoint = point2;
  }
  else {
    lowerPoint = point2;
    higherPoint = point1;
  }
  for (INT i = 0; i < len; i++) {
    x = vEdges[i].point1.x;
    if (vEdges[i].point1.y < vEdges[i].point2.y) {
      lowerYCoord = vEdges[i].point1.y;
      higherYCoord = vEdges[i].point2.y;
    }
    else {
      lowerYCoord = vEdges[i].point2.y;
      higherYCoord = vEdges[i].point1.y;
    }

    if (
        //((lowerPoint.y >= lowerYCoord && lowerPoint.y <= higherYCoord) ||
        //(higherPoint.y >= lowerYCoord && higherPoint.y <= higherYCoord)) &&
        ((lowerPoint.y > lowerYCoord && lowerPoint.y < higherYCoord) ||
        (higherPoint.y > lowerYCoord && higherPoint.y < higherYCoord)) &&
        (x > lowerPoint.x && x < higherPoint.x)
       ) {
      printf("h false %d %d %d %d\n", point1.x, point1.y, point2.x, point2.y);
      return FALSE;
    }

  }
  printf("h true %d %d %d %d\n", point1.x, point1.y, point2.x, point2.y);
  return TRUE;
}

BOOL IsValidAreaV(INT len, Point point1, Point point2, Edge hEdges[len]) {
  Point lowerPoint, higherPoint;
  INT lowerXCoord, higherXCoord, y;
  if (point1.y < point2.y) {
    lowerPoint = point1; 
    higherPoint = point2;
  }
  else {
    lowerPoint = point2;
    higherPoint = point1;
  }
  for (INT i = 0; i < len; i++) {
    y = hEdges[i].point1.y;
    if (hEdges[i].point1.x < hEdges[i].point2.x) {
      lowerXCoord = hEdges[i].point1.x;
      higherXCoord = hEdges[i].point2.x;
    }
    else {
      lowerXCoord = hEdges[i].point2.x;
      higherXCoord = hEdges[i].point1.x;
    }

    if (
        //((lowerPoint.x >= lowerXCoord && lowerPoint.x <= higherXCoord) ||
        //(higherPoint.x >= lowerXCoord && higherPoint.x <= higherXCoord)) &&
        ((lowerPoint.x > lowerXCoord && lowerPoint.x < higherXCoord) ||
        (higherPoint.x > lowerXCoord && higherPoint.x < higherXCoord)) &&
        (y > lowerPoint.y && y < higherPoint.y)
       ) {
      printf("v false %d %d %d %d %d %d %d\n", point1.x, point1.y, point2.x, point2.y, lowerXCoord, higherXCoord, y);
      return FALSE;
    }

  }
  printf("v true %d %d %d %d\n", point1.x, point1.y, point2.x, point2.y);
  return TRUE;
}

BOOL IsPointOnEdgeH(INT x, INT y, INT len, Edge hEdges[len]) {
  INT lowerCoordX, higherCoordX, edgeX1, edgeX2, edgeY;
  for (INT i = 0; i < len; i++) {

    edgeY = hEdges[i].point1.y;
    if (y != edgeY) {
      continue;
    }

    edgeX1 = hEdges[i].point1.x;
    edgeX2 = hEdges[i].point2.x;
    if (edgeX1 < edgeX2) {
      lowerCoordX = edgeX1; 
      higherCoordX = edgeX2;
    }
    else {
      lowerCoordX = edgeX2; 
      higherCoordX = edgeX1;
    }

    if (x <= lowerCoordX && x >= higherCoordX) {
      return TRUE;
    }
  }
  return FALSE;
}

BOOL IsPointOnEdgeV(INT x, INT y, INT len, Edge vEdges[len]) {
  INT lowerCoordY, higherCoordY, edgeY1, edgeY2, edgeX;
  for (INT i = 0; i < len; i++) {

    edgeX = vEdges[i].point1.x;
    if (x != edgeX) {
      continue;
    }

    edgeY1 = vEdges[i].point1.y;
    edgeY2 = vEdges[i].point2.y;
    if (edgeY1 < edgeY2) {
      lowerCoordY = edgeY1; 
      higherCoordY = edgeY2;
    }
    else {
      lowerCoordY = edgeY2; 
      higherCoordY = edgeY1;
    }

    if (y <= lowerCoordY && y >= higherCoordY) {
      return TRUE;
    }
  }
  return FALSE;
}
BOOL IsPointInside(INT x, INT y, INT len, Edge hEdges[len], Edge vEdges[len]) {
  //printf("IsPointInside function\n");
  return TRUE;
}

BOOL IsValidArea(INT len, Point point1, Point point2, Edge vEdges[len], Edge hEdges[len]) {
  // for an area to be valid each point of the rectangle borders has to be 
  // 1. on the border of the shape (edges) 
  // or 
  // 2. inside the shape
  Point lowerCoordY, lowerCoordX, higherCoordX, higherCoordY;

  if (point1.y < point2.y) {
    lowerCoordY = point1; 
    higherCoordY = point2;
  }
  else {
    lowerCoordY = point2; 
    higherCoordY = point1;
  }
  
  if (point1.x < point2.x) {
    lowerCoordX = point1; 
    higherCoordX = point2;
  }
  else {
    lowerCoordX = point2; 
    higherCoordX = point1;
  }
  return TRUE;

  INT j = higherCoordX.x - 1;
  for (INT i = lowerCoordX.x + 1; i <= higherCoordX.x; i++) {
    //printf("%d\n", i);
    if (!(IsPointOnEdgeH(i, lowerCoordX.y, len, hEdges) || IsPointInside(i, lowerCoordX.y, len, hEdges, vEdges))){
      return FALSE;
    }
    if (!(IsPointOnEdgeH(j, higherCoordY.y, len, hEdges) || IsPointInside(j, higherCoordX.y, len, hEdges, vEdges))) {
      return FALSE;
    }
    j--;
  }

  j = higherCoordY.y - 1;
  for (INT i = lowerCoordY.y + 1; i <= higherCoordY.y; i++) {
    if (!(IsPointOnEdgeV(lowerCoordY.x, i, len, vEdges) || IsPointInside(lowerCoordY.x, i, len, hEdges, vEdges))){
      return FALSE;
    }
    if (!(IsPointOnEdgeV(higherCoordY.x, j, len, vEdges) || IsPointInside(higherCoordY.x, j, len, hEdges, vEdges))){
      return FALSE;
    }
    j--;
  }

  return TRUE;
}

LONGLONG Calculate(INT len, INT buff[len][2], Edge vEdges[len], Edge hEdges[len]) {
  LONGLONG maxArea = 0;
  LONGLONG currArea;
  Point point1, point2;
  INT dx, dy;
  for (INT i = 0; i < len-1; i++) {
    for (INT j = i + 1; j < len; j++) {
      printf("%d %d\n", i, j);
      point1.x = buff[i][0];
      point1.y = buff[i][1];
      point2.x = buff[j][0];
      point2.y = buff[j][1];
      dx = Abs(point2.x - point1.x) + 1;
      dy = Abs(point2.y - point1.y) + 1;
      currArea = (LONGLONG)dx * (LONGLONG)dy;
      //printf("%I64d\n", currArea);
      if (IsValidArea(len, point1, point2, vEdges, hEdges)){
        if (maxArea < currArea) {
          maxArea = currArea;
        }
      }
    }
  }
  return maxArea;
}
VOID DetermineGridDims(INT len, INT buff[len][2], INT highestAxisVals[2]) {
  for (INT i = 0; i < len; i++) {
    if (buff[i][0] > highestAxisVals[0]) {
      highestAxisVals[0] = buff[i][0];
    }
    if (buff[i][1] > highestAxisVals[1]) {
      highestAxisVals[1] = buff[i][1];
    }
  }
}

VOID GetVerticalAndHorizontalEdges(INT len, INT buff[len][2], Edge vEdges[len], Edge hEdges[len]) {
  INT vEdgeIndex = 0, hEdgeIndex = 0;
  INT j;
  for (INT i = 0; i < len; i++) {
    j = i + 1;
    if (i == len - 1) {
      j = 0;
    }
    if (buff[i][0] == buff[j][0]) {
      vEdges[vEdgeIndex].point1.x = buff[i][0];
      vEdges[vEdgeIndex].point1.y = buff[i][1];
      vEdges[vEdgeIndex].point2.x = buff[j][0];
      vEdges[vEdgeIndex].point2.y = buff[j][1];
      vEdgeIndex++;
    }
    else if (buff[i][1] == buff[j][1]) {
      hEdges[hEdgeIndex].point1.x = buff[i][0];
      hEdges[hEdgeIndex].point1.y = buff[i][1];
      hEdges[hEdgeIndex].point2.x = buff[j][0];
      hEdges[hEdgeIndex].point2.y = buff[j][1];
      hEdgeIndex++;
    }
    else {
      printf("something went very wrong!\n");
    }
  }
}

INT main() {
  HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  //HANDLE hFile = CreateFileA("input.txt.bak", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  LONGLONG result;
  INT len = DetermineFileDims(hFile);
  INT buff[len][2];
  for (INT i = 0; i < len; i++) {
    buff[i][0] = 0;
    buff[i][1] = 0;
  }
  printf("dim %d\n", len);
  ReadPoints(hFile, len, buff);

  INT highestAxisVals[2] = {0};
  DetermineGridDims(len, buff, highestAxisVals);
  printf("dims 2 %d %d\n", highestAxisVals[0], highestAxisVals[1]);

  Edge vEdges[len], hEdges[len];
  
  result = Calculate(len, buff, vEdges, hEdges);


  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64d\n", result);
  CloseHandle(hFile);

  return 0;
}
