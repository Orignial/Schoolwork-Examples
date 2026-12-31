/*************************************************
Program Name: L9P1A Bill
Programmer: Mateo Muir
Date: 2026 - 11 - 30
Operation: A program to turn lights on and off and then toggle and invert them
**************************************************/
#include <stdio.h>

//Remenants of a Forgotten program
#define LED0 0x01 //1
#define LED1 0x02 //2
#define LED2 0x04 //4
#define LED3 0x08 //8
#define LED4 0x10 //16
#define LED5 0x20 //32
#define LED6 0x40 //64
#define LED7 0x80 //128

//Initalize functions
void PrintBinary(unsigned char cByteChar);//This function was revised to only print out the first 8 bits instead of the full 32
//As well I got rid of the 0d that was printer beforehand to make it nicer

int main(){

    //Initalize the array and user choice
    unsigned char Lights = 0;
    int uchoice = 0;

    while(1){
    //Figure out what the user wants to do
    printf("Choose an Option:\n1. Turn on Light\n2. Turn off Light\n3. Invert Lights\n4. Toggle Light\nOption: ");
    scanf("%i", &uchoice);

    //Switch case for each different option
    switch(uchoice){
        case 1:{
            //Get the users input on which led to turn on
            printf("What led do you wanna turn on? (1-8): ");
            scanf("%i", &uchoice);

            Lights |= (0b00000001 << (uchoice - 1)); //OR the base 0d0000,0000 with the a bitshifted mask of 0d0000,0001 by the users choice
            PrintBinary(Lights);//Print it out
            break;//Exit back to main menu
        }

        case 2:{//Same as case 1, but turning them off, so doing the ones constant of the uchoice
            printf("What Light do you wanna turn off? (1-8): ");
            scanf("%i", &uchoice);

            Lights &= ~(0b00000001 << (uchoice - 1));
            PrintBinary(Lights);
            break;
            }
            

        case 3:{//Invert everything
            Lights ^= ~0;
            PrintBinary(Lights);
            break;
        }

        case 4:{
            while(1){
                //Looping to get the users choice multiple times
                printf("What Light do you wanna toggle? (1-8)");
                printf("\nEnter 67 to exit: ");//Best number i could think of sorry
                scanf("%i", &uchoice);
                if(uchoice == 67){break;}

                //Same as the inverting but for only a single user defined option
                Lights ^= (0b00000001 << (uchoice - 1));//-1 to get to the proper bit
                PrintBinary(Lights);
            }
            }
        }
    }
}



/********************************************************************************
 * Function: PrintBinary(int cByteChar)
 * Coder: Cory Thorp
 * Date: No thanks, I'm full
 * *****************************************************************************/
 void PrintBinary(unsigned char cByteChar)
{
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