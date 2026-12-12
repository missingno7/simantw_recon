/*
 * Early PACK state words for editor and map setup.  Scycle's public interval
 * is one word; a separate recovered array view indexes backward from that
 * public anchor, so this definition owns only the named word itself.
 */
struct MapPoint {
    int x;
    int y;
};

int far StoreArray[5];
int far CurRestPlane;
int far modeButtonState;
int far SMode;
struct MapPoint far EditDragPnt;
int far LastQueenPlane;
char far * far MiscStrs;
int far EditColumns;
int far Scycle;
