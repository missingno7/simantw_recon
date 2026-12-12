struct MapPoint { int x,y; };
struct SpiderImage {
    struct MapPoint dimensions;
    unsigned char pixels[7*16 * 7*16 / 2];
    unsigned char extra[40]; /* provisional */
};
struct SpiderImage far spiderBuf;
