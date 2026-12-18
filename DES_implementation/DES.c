#include <stdio.h>
#include <stdint.h>


#define bit64 unsigned long long int

//const unsigned int ip[64] ={58, 50, 42, 34, 26, 18, 10, 2,
//                            60, 52, 44, 36, 28, 20, 12, 4,
//                            62, 54, 46, 38, 30, 22, 14, 6,
//                            64, 56, 48, 40, 32, 24, 16, 8,
//                            57, 49, 41, 33, 25, 17,  9, 1,
//                            59, 51, 43, 35, 27, 19, 11, 3,
//                            61, 53, 45, 37, 29, 21, 13, 5,
//                            63, 55, 47, 39, 31, 23, 15, 7};

bit64 ip(bit64 input) {
    const int bit_order[8] = { 6, 4, 2, 0, 7, 5, 3, 1 };
    bit64     out          = 0;

    for (int i = 0; i < 8; i++) {
		uint64_t masked = (input >> bit_order[i]) & 0x0101010101010101ULL;  // This way, I can extract the bits I want from each byte of the input(This is possible since each byte of the initial 
        // permutation result has 1 bir from each of the bytes. Inspect any of the rows, you will see that they have 8 bits between them)
        uint8_t  ip_byte = (uint8_t)((masked * 0x8040201008040201ULL) >> 56); // This is a trick that takes the bits from the masked value and puts them in the right order. I multiply the result by a 
        // this constant and the result should be in the top byte of the result(for each row of the IP). I could also just do 64 shifts and table lookups, but I wanted to explore some not so obvious ways.
        out              = (out << 8) | ip_byte; // Here, I shift the existing result to the left by a byte and place the current byte to the rigth.
    }
    return out;
}




int main(void) {
	printf("Hello, World!\n");

    /*unsigned long long num = 0x1111111189A11325ULL;
    uint8_t* b = (uint8_t*)&num;
    uint8_t  target = b[0];
    printf("Target byte: %0x\n", target);*/




    return 0;
}