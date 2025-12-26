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

///////////////////////////////////////////////////////////////////////////////////////
BOOL IsPointInsideOptimized(INT x, INT y, INT len, Edge vEdges[len], Edge hEdges[len]) {
    INT count = 0;
    for (INT i = 0; i < len; i++) {
        INT x1 = vEdges[i].point1.x;
        INT y1 = vEdges[i].point1.y;
        INT y2 = vEdges[i].point2.y;

        // Make sure y1 < y2
        if (y1 > y2) { INT tmp = y1; y1 = y2; y2 = tmp; }

        // Check if vertical edge crosses horizontal ray at y
        if (y > y1 && y <= y2 && x < x1) {
            count++;
        }
    }
    return (count % 2 == 1);
}
BOOL IsPointOnEdgeHOptimized(INT x, INT y, INT len, Edge hEdges[len]) {
    for (INT i = 0; i < len; i++) {
        if (hEdges[i].point1.y != y) continue;
        INT x1 = hEdges[i].point1.x;
        INT x2 = hEdges[i].point2.x;
        if ((x >= x1 && x <= x2) || (x >= x2 && x <= x1)) return TRUE;
    }
    return FALSE;
}

BOOL IsPointOnEdgeVOptimized(INT x, INT y, INT len, Edge vEdges[len]) {
    for (INT i = 0; i < len; i++) {
        if (vEdges[i].point1.x != x) continue;
        INT y1 = vEdges[i].point1.y;
        INT y2 = vEdges[i].point2.y;
        if ((y >= y1 && y <= y2) || (y >= y2 && y <= y1)) return TRUE;
    }
    return FALSE;
}
BOOL IsHorizontalSideValid(INT y, INT x1, INT x2, INT len, Edge hEdges[len], Edge vEdges[len]) {
    // Ensure x1 <= x2
    if (x1 > x2) { INT tmp = x1; x1 = x2; x2 = tmp; }

    for (INT i = 0; i < len; i++) {
        // Check if horizontal edge is at same y
        if (hEdges[i].point1.y != y) continue;

        INT hx1 = hEdges[i].point1.x;
        INT hx2 = hEdges[i].point2.x;
        if (hx1 > hx2) { INT tmp = hx1; hx1 = hx2; hx2 = tmp; }

        // If polygon edge fully covers rectangle segment → valid
        if (hx1 <= x1 && hx2 >= x2) return TRUE;
    }

    // Otherwise, check if rectangle is fully inside polygon
    // Just check endpoints
    if (IsPointInsideOptimized(x1, y, len, vEdges, hEdges) &&
        IsPointInsideOptimized(x2, y, len, vEdges, hEdges))
        return TRUE;

    return FALSE;
}
BOOL IsVerticalSideValid(INT x, INT y1, INT y2, INT len, Edge vEdges[len], Edge hEdges[len]) {
    if (y1 > y2) { INT tmp = y1; y1 = y2; y2 = tmp; }

    for (INT i = 0; i < len; i++) {
        if (vEdges[i].point1.x != x) continue;

        INT vy1 = vEdges[i].point1.y;
        INT vy2 = vEdges[i].point2.y;
        if (vy1 > vy2) { INT tmp = vy1; vy1 = vy2; vy2 = tmp; }

        if (vy1 <= y1 && vy2 >= y2) return TRUE;
    }

    if (IsPointInsideOptimized(x, y1, len, vEdges, hEdges) &&
        IsPointInsideOptimized(x, y2, len, vEdges, hEdges))
        return TRUE;

    return FALSE;
}
BOOL IsValidAreaOptimized(INT len, Point p1, Point p2, Edge vEdges[len], Edge hEdges[len]) {
    INT xMin = (p1.x < p2.x) ? p1.x : p2.x;
    INT xMax = (p1.x > p2.x) ? p1.x : p2.x;
    INT yMin = (p1.y < p2.y) ? p1.y : p2.y;
    INT yMax = (p1.y > p2.y) ? p1.y : p2.y;

    // Check each rectangle side
    if (!IsHorizontalSideValid(yMin, xMin, xMax, len, hEdges, vEdges)) return FALSE;
    if (!IsHorizontalSideValid(yMax, xMin, xMax, len, hEdges, vEdges)) return FALSE;
    if (!IsVerticalSideValid(xMin, yMin, yMax, len, vEdges, hEdges)) return FALSE;
    if (!IsVerticalSideValid(xMax, yMin, yMax, len, vEdges, hEdges)) return FALSE;

    return TRUE;
}
///////////////////////////////////////////////////////////////////////////////////////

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

BOOL IsPointOnEdgeH(INT x, INT y, INT len, Edge hEdges[len]) {
  INT lowerCoordX, higherCoordX, edgeX1, edgeX2, edgeY;
  ////printf("h edges point1 %d %d point2 %d %d\n", hEdges[0].point1.x, hEdges[0].point1.y, hEdges[0].point2.x, hEdges[0].point2.y);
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

    ////printf("---------------%d %d %d\n", x, lowerCoordX, higherCoordX);
    if (x >= lowerCoordX && x <= higherCoordX) {
      ////printf("on edge h %d %d\n", x, y);
      return TRUE;
    }
  }
  ////printf("not on edge h %d %d\n", x, y);
  return FALSE;
}

BOOL IsPointOnEdgeV(INT x, INT y, INT len, Edge vEdges[len]) {
  INT lowerCoordY, higherCoordY, edgeY1, edgeY2, edgeX;
  ////printf("v edges point1 %d %d point2 %d %d\n", vEdges[0].point1.x, vEdges[0].point1.y, vEdges[0].point2.x, vEdges[0].point2.y);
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

    ////printf("---------------%d %d %d\n", y, lowerCoordY, higherCoordY);
    if (y >= lowerCoordY && y <= higherCoordY) {
      ////printf("on edge v %d %d\n", x, y);
      return TRUE;
    }
  }
  ////printf("not on edge v %d %d\n", x, y);
  return FALSE;
}
BOOL IsPointInside(INT x, INT y, INT len, Edge hEdges[len], Edge vEdges[len], INT max[2]) {
  //printf("IsPointInside... testing x=%d y=%d\n", x, y);
  INT xMax = max[0];
  INT yMax = max[1];
  BOOL up = FALSE, down = FALSE, left = FALSE, right = FALSE;

  INT lowerCoordY, higherCoordY, lowerCoordX, higherCoordX, edgeY1, edgeY2, edgeX1, edgeX2;

  for (INT i = x + 1; i <= xMax; i++) {
    //printf("i(x)=%d\n", i);
    if (right) break;
    for (INT j = 0; j < len; j++) {
      edgeX1 = vEdges[j].point1.x;
      //printf("j=%d comparing edges to i(x) %d %d %d %d\n", j, vEdges[i].point1.x, vEdges[i].point1.y, vEdges[i].point2.x, vEdges[i].point2.y);
      if (i != edgeX1) {
        continue;
      }

      edgeY1 = vEdges[j].point1.y;
      edgeY2 = vEdges[j].point2.y;
      if (edgeY1 < edgeY2) {
        lowerCoordY = edgeY1; 
        higherCoordY = edgeY2;
      }
      else {
        lowerCoordY = edgeY2; 
        higherCoordY = edgeY1;
      }

      if (y <= higherCoordY && y >= lowerCoordY) {
        right = TRUE;
        break;
      }
    }     
  }
  if (!right) {
    //printf("right if FALSE\n");
    return FALSE;
  }

  for (INT i = x - 1; i >= 0; i--) {
    if (left) break;
    for (INT j = 0; j < len; j++) {
      edgeX1 = vEdges[j].point1.x;
      if (i != edgeX1) {
        continue;
      }

      edgeY1 = vEdges[j].point1.y;
      edgeY2 = vEdges[j].point2.y;
      if (edgeY1 < edgeY2) {
        lowerCoordY = edgeY1; 
        higherCoordY = edgeY2;
      }
      else {
        lowerCoordY = edgeY2; 
        higherCoordY = edgeY1;
      }

      if (y <= higherCoordY && y >= lowerCoordY) {
        left = TRUE;
        break;
      }
    }     
  }
  if (!left) {
    //printf("left if FALSE\n");
    return FALSE;
  }

  for (INT i = y + 1; i <= yMax; i++) {
    if (up) break;
    for (INT j = 0; j < len; j++) {
      edgeY1 = hEdges[j].point1.y;
      if (i != edgeY1) {
        continue;
      }

      edgeX1 = hEdges[j].point1.x;
      edgeX2 = hEdges[j].point2.x;
      if (edgeX1 < edgeX2) {
        lowerCoordX = edgeX1; 
        higherCoordX = edgeX2;
      }
      else {
        lowerCoordX = edgeX2; 
        higherCoordX = edgeX1;
      }

      if (x <= higherCoordX && x >= lowerCoordX) {
        up = TRUE;
        break;
      }
    }     
  }
  if (!up) {
    //printf("up if FALSE\n");
    return FALSE;
  }

  for (INT i = y - 1; i >= 0; i--) {
    if (down) break;
    for (INT j = 0; j < len; j++) {
      edgeY1 = hEdges[j].point1.y;
      if (i != edgeY1) {
        continue;
      }

      edgeX1 = hEdges[j].point1.x;
      edgeX2 = hEdges[j].point2.x;
      if (edgeX1 < edgeX2) {
        lowerCoordX = edgeX1; 
        higherCoordX = edgeX2;
      }
      else {
        lowerCoordX = edgeX2; 
        higherCoordX = edgeX1;
      }

      if (x <= higherCoordX && x >= lowerCoordX) {
        down = TRUE;
        break;
      }
    }     
  }
  if (!down) {
    //printf("down if FALSE\n");
    return FALSE;
  }

  //printf("up and down and left and right all TRUE\n");
  return TRUE;

  //////printf("max %d %d\n", xMax, yMax); 
  
  ////printf("up %d and down %d and left %d and right %d\n", up, down, left, right);
  //return FALSE;
}

BOOL IsValidArea(INT len, Point point1, Point point2, Edge vEdges[len], Edge hEdges[len], INT max[2]) {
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

  INT j = higherCoordX.x - 1;
  for (INT i = lowerCoordX.x + 1; i <= higherCoordX.x; i++) {
    if (!(IsPointOnEdgeH(i, lowerCoordX.y, len, hEdges) || IsPointInside(i, lowerCoordX.y, len, hEdges, vEdges, max))){
      //printf("Is valid area FALSE left->right\n");
      return FALSE;
    }
    if (!(IsPointOnEdgeH(j, higherCoordY.y, len, hEdges) || IsPointInside(j, higherCoordX.y, len, hEdges, vEdges, max))) {
      //printf("Is valid area FALSE right->left\n");
      return FALSE;
    }
    j--;
  }

  j = higherCoordY.y - 1;
  for (INT i = lowerCoordY.y + 1; i <= higherCoordY.y; i++) {
    if (!(IsPointOnEdgeV(lowerCoordY.x, i, len, vEdges) || IsPointInside(lowerCoordY.x, i, len, hEdges, vEdges, max))){
      //printf("Is valid area FALSE down->up\n");
      return FALSE;
    }
    if (!(IsPointOnEdgeV(higherCoordY.x, j, len, vEdges) || IsPointInside(higherCoordY.x, j, len, hEdges, vEdges, max))){
      //printf("Is valid area FALSE up->down\n");
      return FALSE;
    }
    j--;
  }

  //printf("Is Valid Area TRUE\n");
  return TRUE;
}

LONGLONG Calculate(INT len, INT buff[len][2], Edge vEdges[len], Edge hEdges[len], INT max[2]) {
  LONGLONG maxArea = 0;
  LONGLONG currArea;
  Point point1, point2;
  INT dx, dy;
  for (INT i = 0; i < len-1; i++) {
    for (INT j = i+1; j < len; j++) {
      point1.x = buff[i][0];
      point1.y = buff[i][1];
      point2.x = buff[j][0];
      point2.y = buff[j][1];
      dx = Abs(point2.x - point1.x) + 1;
      dy = Abs(point2.y - point1.y) + 1;
      currArea = (LONGLONG)dx * (LONGLONG)dy;
      //printf("\npoint1 coords %d %d point2 coords %d %d. Area=%I64d\n", point1.x, point1.y, point2.x, point2.y, currArea);
      //if (IsValidArea(len, point1, point2, vEdges, hEdges, max)){
      if (IsValidAreaOptimized(len, point1, point2, vEdges, hEdges)){
        if (maxArea < currArea) {
          maxArea = currArea;
          printf("new max area %I64d\n", maxArea);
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
      ////printf("something went very wrong!\n");
    }
  }
}


INT main() {
  //HANDLE hFile = CreateFileA("input.txt", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  HANDLE hFile = CreateFileA("input.txt.bak", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
  LONGLONG result;
  INT len = DetermineFileDims(hFile);
  INT buff[len][2];
  for (INT i = 0; i < len; i++) {
    buff[i][0] = 0;
    buff[i][1] = 0;
  }
  ////printf("dim %d\n", len);
  ReadPoints(hFile, len, buff);

  INT highestAxisVals[2] = {0};
  DetermineGridDims(len, buff, highestAxisVals);

  Edge vEdges[len], hEdges[len];

  GetVerticalAndHorizontalEdges(len, buff, vEdges, hEdges);

  result = Calculate(len, buff, vEdges, hEdges, highestAxisVals);

  // too lazy to use WinAPI here, microshit doesnt have a normal function to display numbers instead of strings
  printf("res %I64d\n", result);
  CloseHandle(hFile);

  return 0;
}
