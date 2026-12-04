
#ifndef Py_BITSET_H
#define Py_BITSET_H
#ifdef __cplusplus
extern "C" {
#endif

/* Bitset interface */

#ifndef BYTE
#define BYTE unsigned char
#endif

/* The historical name "bitset" collides with std::bitset whenever a
 * translation unit pulls the std namespace into global scope before
 * including Python.h.  Keep the type name unique; the underlying type
 * (and therefore the libpython ABI) is unchanged. */
typedef BYTE *py_bitset;

py_bitset newbitset(int nbits);
void delbitset(py_bitset bs);
#define testbit(ss, ibit) (((ss)[BIT2BYTE(ibit)] & BIT2MASK(ibit)) != 0)
int addbit(py_bitset bs, int ibit); /* Returns 0 if already set */
int samebitset(py_bitset bs1, py_bitset bs2, int nbits);
void mergebitset(py_bitset bs1, py_bitset bs2, int nbits);

#define BITSPERBYTE	(8*sizeof(BYTE))
#define NBYTES(nbits)	(((nbits) + BITSPERBYTE - 1) / BITSPERBYTE)

#define BIT2BYTE(ibit)	((ibit) / BITSPERBYTE)
#define BIT2SHIFT(ibit)	((ibit) % BITSPERBYTE)
#define BIT2MASK(ibit)	(1 << BIT2SHIFT(ibit))
#define BYTE2BIT(ibyte)	((ibyte) * BITSPERBYTE)

#ifdef __cplusplus
}
#endif
#endif /* !Py_BITSET_H */
