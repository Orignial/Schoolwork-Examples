/*************************************************
Program Name: L9P1B
Programmer: Mateo Muir
Date: 2026 - 11 - 30
Operation: This program makes a led go blinky blinky
**************************************************/
#include <stdio.h>
#include <unistd.h> //For the sleep() function (https://www.geeksforgeeks.org/c/sleep-function-in-c/)

#define clearscreen printf("\e[1;1H\e[2J");//Defining a function to clear the screen instead of typing it

//Initalize the functions
void PrintBinary(unsigned char cByteChar);

int main(){
    //Initalize the variables
    unsigned char Lights = 0;
    int count = 0;

    //Get the users option and then put it in a switch
    int uchoice = 0;
    printf("Choose an Option:\n1. Shift Left\n2. Shift Right\n3. Ping Pong\nOption: ");
    scanf("%i", &uchoice);

    switch(uchoice){
        //Shift left case
        case 1:{
            for(int i = 0; i < 8;){//Looping through the 8 bits
            clearscreen;
            Lights |= (0b00000001 << i);//Turn on the light at the looped position
            PrintBinary(Lights);//Print it out
            Lights &= ~(0b00000001 << i);//Turn the light off again after printing
            sleep(1);//Wait for one second
            count++;//Increase the amount of times its printed out
            i++;//Increase the loop to the next bit
                if(i == 8){//if you're at one end, restart to the other
                    i = 0;
                }
                if(count == 20){//If its printed 20 times, end the program
                    break;
                }
        
            }
            break;
        }

        //Shift Right case
        case 2:{//Copying and pasting the last one didn't work so I had to come up with a different strategy. \_o_/
            for(int i = 7; count < 20;){//Loop throught until the 20th loop, I think it broke tho? and just works as an infinite loop
                clearscreen;
                Lights |= (0b00000001 << i);//Turn on at loop spot
                PrintBinary(Lights);//Print it out
                Lights &= ~(0b00000001 << i);//Turn off the light
                sleep(1);//Sleep for one second
                count++;//Increase the count
                if(count == 20){//If you've printed 20 times, exit the program
                    break;
                }
                if(i == 0){//If it gets to the furthest right side, reset to the left
                    i = 7;
                } else {//Otherwise decrease the position
                    i--;
                }
            }
            break;
        }
        
        //Ping Pong / Back and Forth case
        case 3:{
            int i = 0;
            while(count != 20){//While it hasn't run 20 times //For some reason this doesn't stop it at 20 iterations, but the program works if I add a if later? dunno tbh
                if(i == 0){//If its at the right side run this one
                    for(; i < 7;){//Same print series as case 1
                        clearscreen;
                        Lights |= (0b00000001 << i);
                        PrintBinary(Lights);
                        Lights &= ~(0b00000001 << i);
                        sleep(1);
                        count++;
                        i++;
                        if(count == 20){break;}//Check if count is 20 and break
                    }
                }
                else if(i == 7){//If its at the left side run this one
                    for(; i > 0;){//Same print series as case 2
                        clearscreen;
                        Lights |= (0b00000001 << i);
                        PrintBinary(Lights);
                        Lights &= ~(0b00000001 << i);
                        sleep(1);
                        count++;
                        i--;
                        if(count == 20){break;}//Check if count is 20 and break
                    }
                }
                }
            break;
        }
    }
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