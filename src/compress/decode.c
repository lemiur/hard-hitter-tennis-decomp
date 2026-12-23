// decode.c -- unpacks compressed data: stored, sliding window (LZSS) or run lengths
//
// Two headers occur. The long one has 8 bytes that aren't read here, then a byte each for the algorithm, the byte order
// and the mode, an unused byte, and the unpacked size. The short one has the first three in one byte, then the size and
// an unused byte. Modes 0 to 2 have one block of data, mode 3 has blocks up to an empty one. The byte order is noted
// but never used: numbers are read with the high byte first.

#include "common.h"

static DWORD read_2(void);
static DWORD read_4(void);
static void *DecodeNoCompress(void);
static void *DecodeSlide(void);
static void *DecodeRunLen(void);

// by algorithm
static void *(*functbl[10])() = {
    DecodeNoCompress,
    DecodeSlide, DecodeSlide, DecodeSlide, DecodeSlide, DecodeSlide,
    DecodeRunLen, DecodeRunLen, DecodeRunLen, DecodeRunLen
};

static DWORD mode;
static DWORD endian;
static DWORD algo;
static DWORD length;
static BYTE *source;
static BYTE *dest;

/*
================
Compress_DecodeDataHeap

Unpacks data with the long header into memory of its own, which Compress_FreeHeap releases
================
*/
void *Compress_DecodeDataHeap(void *s)
{
    size_t size;
    DWORD n;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    void *next;
    void *heap;

    source = s;
    source += 8;
    algo = *source++;
    endian = *source++;
    mode = *source++;
    source++;
    size = read_4();

    heap = Mem_AllocWithType(-11, size);
    dest = heap;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        next = functbl[algo]();
        break;
    case 3:
        while ((next = functbl[algo]()) != NULL) {
        }
    }
    return heap;
}

/*
================
Compress_FreeHeap
================
*/
void Compress_FreeHeap(void *heap)
{
    Mem_Free(heap);
}

/*
================
Compress_GetDecodeSize

Returns the unpacked size of data with the short header
================
*/
size_t Compress_GetDecodeSize(void *data)
{
    size_t size;
    void *next;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    BYTE flag;

    source = data;
    flag = *source++;
    size = read_4();

    return size;
}

/*
================
Compress_DecodeData

Unpacks data with the short header from s to d and returns the unpacked size
================
*/
size_t Compress_DecodeData(void *d, void *s)
{
    size_t size;
    DWORD n;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    void *next;
    BYTE flag;

    source = s;
    dest = d;

    flag = *source++;
    algo = (BYTE) (flag & 0x1F);
    endian = (BYTE) ((flag >> 5) & 1);
    mode = (BYTE) ((flag >> 6) & 3);
    size = read_4();
    source++;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        next = functbl[algo]();
        break;
    case 3:
        while ((next = functbl[algo]()) != NULL) {
        }
    }
    return size;
}

/*
================
Compress_DecodeDataCallBack

Unpacks data with the long header piece by piece into a 32 KB buffer. func gets the destination, the buffer and the
number of 16-bit words in it, and does the copying.
NOTE: in modes 0 to 2 the original gives s to Compress_DecodeData, which takes its first bytes for a short header
================
*/
void Compress_DecodeDataCallBack(void *d, void *s, void (*func)())
{
    DWORD n;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    void *next;
    size_t l;
    BYTE *buf;

    buf = Mem_AllocWithType(-11, 32 * 1024);
    source = s;

    source += 8;
    algo = *source++;
    endian = *source++;
    mode = *source++;
    source++;
    source += 4;

    switch (mode) {
    case 0:
    case 1:
    case 2:
        l = Compress_DecodeData(buf, s);
        func(d, buf, l >> 1);
        break;
    case 3:
        source += 4;
        for (;;) {
            dest = buf;
            next = functbl[algo]();
            if (!next) {
                break;
            }
            l = (BYTE *) next - buf;
            func(d, buf, l >> 1);
            d = (BYTE *) d + l;
        }
    }
    Mem_Free(buf);
}

/*
================
read_2

Reads a 16-bit number, high byte first
================
*/
static DWORD read_2(void)
{
    DWORD n;

    n = *source++;
    n <<= 8;
    n |= *source++;

    return n;
}

/*
================
read_4

Reads a 32-bit number, high byte first
================
*/
static DWORD read_4(void)
{
    DWORD n;

    n = *source++;
    n <<= 8;
    n |= *source++;
    n <<= 8;
    n |= *source++;
    n <<= 8;
    n |= *source++;

    return n;
}

/*
================
DecodeNoCompress

Copies a block that isn't compressed. Returns the end of the unpacked data, or NULL if the block is empty
================
*/
static void *DecodeNoCompress(void)
{
    length = read_4();
    if ((length &= 0xFFFFFF) == 0) {
        return NULL;
    }
    while (length--) {
        *dest++ = *source++;
    }
    return dest;
}

// algorithms 1 to 5: how a 16-bit reference is divided into distance and length
static DWORD slidemasktbl[] = { 0x1FF, 0x3FF, 0x7FF, 0xFFF, 0x1FFF };
static DWORD slideshifttbl[] = { 9, 10, 11, 12, 13 };

/*
================
DecodeSlide

Unpacks a block of single bytes and references to earlier output. 32 flags at a time say which is which, starting at the
lowest bit. A reference has the distance in its low bits and the length less 3 above them. Returns the end of the
unpacked data, or NULL if the block is empty
================
*/
static void *DecodeSlide(void)
{
    BOOL done;
    DWORD flag;
    DWORD mask;
    DWORD n;
    DWORD match;
    BYTE *p;
    DWORD slidemask;
    DWORD slideshift;
    int i;    // unused in the original as well: the debug info lists it and the stack frame has room for it
    BYTE c;    // unused as well

    slidemask = slidemasktbl[algo - 1];
    slideshift = slideshifttbl[algo - 1];

    length = read_4();
    if ((length &= 0xFFFFFF) == 0) {
        return NULL;
    }
    for (done = FALSE; !done;) {
        flag = read_4();
        length -= 4;
        for (mask = 1; mask; mask <<= 1) {
            if (flag & mask) {
                n = read_2();
                length -= 2;

                p = dest - (n & slidemask);
                match = (n >> slideshift) + 3;

                do {
                    *dest++ = *p++;
                } while (--match);
            } else {
                *dest++ = *source++;
                length--;
            }
            if (length == 0) {
                done = TRUE;
                break;
            }
        }
    }

    return dest;
}

// algorithms 6 to 9: whether counts have 16 bits, and whether the unit is 2 bytes
static BOOL rl_lmode[] = { FALSE, FALSE, TRUE, TRUE };
static BOOL rl_dmode[] = { FALSE, TRUE, FALSE, TRUE };

/*
================
DecodeRunLen

Unpacks a block of runs and stored stretches, told apart by flags as in DecodeSlide. Returns the end of the unpacked
data.
NOTE: unlike the other two, the original doesn't return NULL for an empty block, so mode 3 never ends with this one
================
*/
static void *DecodeRunLen(void)
{
    BOOL done;
    DWORD flag;
    DWORD mask;
    DWORD count;
    BYTE data;
    BYTE data2;
    BOOL lmode;
    BOOL dmode;

    lmode = rl_lmode[algo - 6];
    dmode = rl_dmode[algo - 6];

    length = read_4();
    length &= 0xFFFFFF;

    for (done = FALSE; !done;) {
        flag = read_4();
        length -= 4;

        for (mask = 1; mask; mask <<= 1) {
            if (flag & mask) {
                count = *source++;
                length--;
                if (lmode) {
                    count <<= 8;
                    count |= *source++;
                    length--;
                }
                data = *source++;
                length--;
                if (dmode) {
                    data2 = *source++;
                    length--;

                    do {
                        *dest++ = data;
                        *dest++ = data2;
                    } while (--count);
                } else {
                    do {
                        *dest++ = data;
                    } while (--count);
                }
            } else {
                count = *source++;
                length--;
                if (lmode) {
                    count <<= 8;
                    count |= *source++;
                    length--;
                }
                if (dmode) {
                    count <<= 1;
                }
                length -= count;
                for (; count; count--) {
                    *dest++ = *source++;
                }
            }
            if (length == 0) {
                done = TRUE;
                break;
            }
        }
    }

    return dest;
}
