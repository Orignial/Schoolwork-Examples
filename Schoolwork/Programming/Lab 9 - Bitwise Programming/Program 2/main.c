/*************************************************
Program Name: L9P2
Programmer: Mateo Muir
Date: 2026 - 11 - 30
Operation: This program creates a super secret cipher nobody could ever break, not even ram altman
**************************************************/
#include <stdio.h>

//Where the function at
void PrintBinary(unsigned char cByteChar);//thanks ;)

int main(){
    //Initalize the char
    unsigned char laylow = 0;

    //Get the char
    printf("Enter a Char: ");laylow = getchar();

    //Print out all the originals
    printf("\nOriginal Values: \n");
    printf("ASCII: 0d%i\n", laylow);
    printf("Hex: 0x%x\n", laylow);
    printf("Binary: 0b");PrintBinary(laylow);printf("\n");

    //Encoding
    laylow = (laylow << 4) | (laylow >> 4); //Using the bits twice, shift one left by 4, and one right by 4
    printf("Bit Flip: 0b");PrintBinary(laylow);//Then or them together and then BLAMO you got it flipped
    laylow ^= 0x5A;//Encode it with the fancy cipher we were given
    printf("Encode dat: 0b");PrintBinary(laylow);

    //Print out encoded
    printf("\nEncoded Value: \n");
    printf("Char: %c\n", laylow);
    printf("ASCII: 0d%i\n", laylow);
    printf("Hex: 0x%x\n", laylow);
    printf("Binary: 0b");PrintBinary(laylow);printf("\n");

    //Decode and print out
    laylow ^= 0x5A;
    printf("unverted: ");PrintBinary(laylow);
    laylow = (laylow << 4) | (laylow >> 4);//Same thing as before, OR the shift left and right together then thats your original
    printf("Original Value: %c", laylow);//We did it
}

/********************************************************************************
 * Function: PrintBinary(int cByteChar)
 * Coder: Cory Thorp
 * Date: No thanks, I'm full
 * *****************************************************************************/
 void PrintBinary(unsigned char cByteChar){
    char cSteps = 0;
    
    //Output in binary format
    //printf(" 0b"); - Removing the 0b before dont need it for the christmas spirit
    for(int iIndex = 7; iIndex >= 0; iIndex--)      //Start at MSB - Changed it to 7, instead of 31 so it only prints out 8 bits
    {
        cSteps = cByteChar >> iIndex;               //shift bytes to right by current value in index
        if(cSteps & 0x01)printf("1");               //if cstep bitwise and with 0b00000001 is true, print 1
        else printf("0");                           //otherwise print a 0
    }
    printf("\n");
       
}