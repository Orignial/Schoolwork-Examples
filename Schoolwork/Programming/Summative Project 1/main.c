/******************************************************************************
Program: ELTR1102 Summative Project 1
Coder: Mateo Muir
Date: S:2026 - 10 - 06 E:2026 - 10 - 27
Purpose: A menu driven calculator for common EET principals (Ohm's law, series parallel resistance, power)
*******************************************************************************/
#include <stdio.h>

//Terminal colours and result divider (Colour stuff was taken from Stack Overflow)
//(https://stackoverflow.com/questions/3219393/stdlib-and-colored-output-in-c)
#define CYAN  "\x1b[1;36m"
#define GREEN "\x1b[1;32m"
#define RESET "\x1b[0m"
#define LINE  "----------------------------------------"

//Initalize all dem Functions
void clear_terminal();
int validate(float i);
static void flush_input(void);

int main() //So this is where it all began
{
    int decimals = 2; //Number of decimal places used for every result (0 - 4)

while(1){ //Forever Loop
    int UOption = 0; //Resetting the user option to 0 every time the loop restarts.

    //Printing out a fancy title and the menu options for the user to choose from
    printf("\n" CYAN "========================================" RESET "\n");
    printf(CYAN "       Personal EET Calculator" RESET "\n");
    printf(CYAN "========================================" RESET "\n");
    printf("1. Ohm's Law Calculator (V = I * R)\n");
    printf("2. Series Resistor Calculator\n");
    printf("3. Parallel Resistor Calculator\n");
    printf("4. Power Calculator (P = V * I)\n");
    printf("5. Exit :(\n");
    printf("6. Change Decimal Places (currently %i)\n", decimals); //Fancy extra credit for decimal places ;)
    printf("Choose an option: ");
    scanf("%i",&UOption);

    //Exit Screen when user chooses to exit
    if(UOption == 5){ //Check if user wants to exit
        clear_terminal(); //Clear the screen for a clean goodbye
        printf(CYAN "========================================" RESET "\n");
        printf(CYAN "       Personal EET Calculator" RESET "\n");
        printf(CYAN "========================================" RESET "\n\n");
        printf("   Thanks for using the calculator!\n\n");
        printf("   " GREEN "Ohm's Law  |  Series  |  Parallel  |  Power" RESET "\n\n");
        printf(CYAN "========================================" RESET "\n");
        printf("             Goodbye! :)\n");
        printf(CYAN "========================================" RESET "\n\n");
        return 0;
    }
    
    switch(UOption){//Switch statement to choose which calculator to use base off user input
    //Option 1 - Ohm's Law
    case 1:{
        char OhmOption; //Initialize the variable for the user to choose what they want to calculate
        float Current, Resistance, Voltage; //Initialize the variables for the user to input values into
        clear_terminal(); //Clear the terminal for a clean look
        do{//Do while loop to print out the Ohm's law formula and ask the user what they want to calculate until they input a valid option
            printf("Ohm's Law: V = I * R\n");
            printf("What value do you want to compute (V/I/R): ");scanf(" %c", &OhmOption);
        }
        while(OhmOption != 'V' && OhmOption != 'v' && OhmOption != 'I' && OhmOption != 'i'&& OhmOption != 'R'&& OhmOption != 'r');
        if(OhmOption == 'V' || OhmOption == 'v'){//If the user wants to calculate voltage, ask for current and resistance, validate them, and calculate voltage
            clear_terminal();
            do{printf("Enter Current (A): ");
            while(scanf(" %f", &Current) != 1){//If the user inputs a non-number, ask them to input a valid number
                printf("Enter a valid current: ");
                flush_input();
                }
            }
            while(validate(Current) != 0);//Calling my custom validate function to make sure the user inputs a number greater than 0 
            do{printf("Enter Resistance (Ohm): ");
            while(scanf(" %f", &Resistance) != 1){
                printf("Enter a valid Resistance: ");
                flush_input();//If the user inputs a non-number, it'll flush the input buffer and ask them to input a valid number
            }
            }
            while(validate(Resistance) != 0);
            
            Voltage = Current * Resistance; //Math to calculate voltage

            //Print out the result with the number of decimal places specified by the user and make it fancy
            printf("\n" LINE "\n");
            printf("Voltage = " GREEN "%.*f V" RESET "\n", decimals, Voltage);//The * is the number of decimal places specified by the user, under the Var 'decimals'
            printf(LINE "\n\n");
            break;//Exit out of the switch and go to menu
        }
        else if(OhmOption == 'I' || OhmOption == 'i'){ //Same same but with Current instead of Voltage
            clear_terminal();
            do{printf("Enter Voltage (V): ");
            while(scanf(" %f", &Voltage) != 1){
                printf("Enter a valid voltage: ");
                flush_input();
            }
            }
            while(validate(Voltage) != 0);
            do{printf("Enter Resistance (Ohm): ");
            while(scanf(" %f", &Resistance) != 1){
                printf("Enter a valid resistance: ");
                flush_input();
            }
            }
            while(validate(Resistance) != 0);
            
            Current = Voltage / Resistance;
            printf("\n" LINE "\n");
            printf("Current = " GREEN "%.*f A" RESET "\n", decimals, Current);
            printf(LINE "\n\n");
            break;
        }
        else if(OhmOption == 'R' || OhmOption == 'r'){//My favorite one, calculating resistance.
            clear_terminal();
            do{printf("Enter Voltage (V): ");
            while(scanf(" %f", &Voltage) != 1){
                printf("Enter a valid voltage: ");
                flush_input();
            }
            }
            while(validate(Voltage) != 0);
            do{printf("Enter Current (A): ");
            while(scanf(" %f", &Current) != 1){
                printf("Enter a valid current: ");
                flush_input();
            }
            }
            while(validate(Current) != 0);
            
            Resistance = Voltage / Current; //Doing the math to calculate the resistance
            printf("\n" LINE "\n");
            printf("Resistance = " GREEN "%.*f Ohm(s)" RESET "\n", decimals, Resistance);//Print out the results of the math
            printf(LINE "\n\n");
            break;//Break out of the switch and go back to the menu
        }
        break;
    }
    //Option 2 - Series Resistor Calculator
    case 2:{
        //Initalize variables for the number of resistors, the value of each resistor, and the total resistance
        int nResistors;
        float rValue, rTotal = 0.0;

        clear_terminal();//Clear it again baby
        printf("RT = R1 + R2 + R3 + ....\n");//Print that out so the user knows what the formula is
        do{printf("How many Resistors in Series: "); //Always gotta pop the questions
        while(scanf(" %i", &nResistors) != 1){//Validate it
            printf("Enter a valid number of Resistors: ");//Nuh uh that wrong follow the prompt
            flush_input();//flush that
        }
        }
        while(validate(nResistors) != 0); //Validate, Validate baby
        for(int i = 1; i <=nResistors; i++){//For loop to ask for the value of each resistor and add it to the total resistance
            do{printf("Enter Resistor %i value (Ohm): ", i);
            while(scanf("%f", &rValue) != 1){
                printf("Enter a valid resistance: "); //seriously follow the prompt
                flush_input();
            }
            }
            while(validate(rValue) != 0);
            rTotal = rTotal + rValue;//Add it to the total resistance
        }

        //Print out the total resistance with the number of decimal places specified by the user and make it fancy
        printf("\n" LINE "\n");
        printf("Total Resistance = " GREEN "%.*f Ohm(s)" RESET "\n", decimals, rTotal); //Units
        printf(LINE "\n\n");
        break;
    }
    //Option 3 - Parallel Resistor Calculator
    case 3:{

        //You know the drill, initialize those variables
        int nResistors;
        float rValue, rTotal = 0.0;
        
        clear_terminal();//Clear it too!
        printf("RT =  1 / R1 + 1 / R2 + 1 / R3 + ....\n");//Formula fho sho
        do{printf("How many Resistors in Parallel: ");
            while(scanf(" %i", &nResistors) != 1){
                printf("Enter a valid number of resistors: ");//This is like the 5th time I've said this but seriously follow the prompt
                flush_input();//spin it round and round and flush it down the drain
            }
        }
        while(validate(nResistors) != 0 ); //When the input is valid itll break the loop
        for(int i = 1; i <=nResistors; i++){//For loop add those values up
            do{printf("Enter Resistor %i value (Ohm): ", i);
            while(scanf("%f", &rValue) != 1){
                printf("Enter a valid resistor value: "); //And here we are again, follow the prompt
                flush_input();
            }}
            while(validate(rValue) != 0);
            rTotal = rTotal + 1/rValue;
        }
        rTotal = 1 / rTotal; //Math to calculate total resistance
        //Then print it out nice for me
        printf("\n" LINE "\n");
        printf("Total Resistance = " GREEN "%.*f Ohm(s)" RESET "\n", decimals, rTotal); //Units
        printf(LINE "\n\n");
        break;
    }
    //Option 4 - Power Calculator
    case 4:{
        //Clear it and initalize once again
        clear_terminal();
        char POption;
        float Power, Voltage, Current;

        //Do while away with all my problems(ask the user what they want to calculate until they input a valid option)
        do{
            printf("Power Formula: P = V * I\n");
            printf("What value do you want to compute (P/V/I): ");scanf(" %c", &POption);
        }
        while(POption != 'P' && POption != 'p' && POption != 'V' && POption != 'v'&& POption != 'I'&& POption != 'i'); //Make sure its an option!
        if(POption == 'P' || POption == 'p'){ //UNLIMITED POWAHHHHHHHHHHHH
            clear_terminal();
            do{printf("Enter Voltage (V): ");//The same stuff again as ohm's law but with power instead
            while(scanf(" %f", &Voltage) != 1){
                printf("Enter a valid voltage: ");//You probavbly got it by now?
                flush_input();//Flush that input!
            }
            }
            while(validate(Voltage) != 0);//Make sure voltage is greater than 0
            do{printf("Enter Current (A): ");//Prompt the current
            while(scanf(" %f", &Current) != 1){
                printf("Enter a valid current: ");
                flush_input();
            }
            }
            while(validate(Current) != 0);
            
            //Calculate the power and print it out with the number of decimal places specified by the user
            Power = Voltage * Current;
            printf("\n" LINE "\n");
            printf("Power = " GREEN "%.*f W" RESET "\n", decimals, Power);
            printf(LINE "\n\n");
            break;//Break to main menu
        }
        if(POption == 'V' || POption == 'v'){//Same as power but voltage etc,
            clear_terminal();
            do{printf("Enter Power (W): ");
            while(scanf(" %f", &Power) != 1){
                printf("Enter a valid power: ");
                flush_input();
            }
            }
            while(validate(Power) != 0);
            do{printf("Enter Current (A): ");
            while(scanf(" %f", &Current) != 1){
                printf("Enter a valid current: ");
                flush_input();
            }
            }
            while(validate(Current) != 0);
            
            Voltage = Power / Current;
            printf("\n" LINE "\n");
            printf("Voltage = " GREEN "%.*f V" RESET "\n", decimals, Voltage);
            printf(LINE "\n\n");
            break;
        }
        if(POption == 'I' || POption == 'i'){//Same as power but current etc,
            clear_terminal();
            do{printf("Enter Voltage (V): ");
            while(scanf(" %f", &Voltage) != 1){
                printf("Enter a valid voltage: ");
                flush_input();
            }
            }
            while(validate(Voltage) != 0);
            do{printf("Enter Power (W): ");
            while(scanf(" %f", &Power) != 1){
                printf("Enter a valid power: ");
                flush_input();
            }
            }
            while(validate(Power) != 0);
            
            Current = Power / Voltage;
            printf("\n" LINE "\n");
            printf("Current = " GREEN "%.*f A" RESET "\n", decimals, Current);
            printf(LINE "\n\n");
            break;
        }
        break;
    }
    //Option 6 - Decimal places used
    case 6:{
        //Clear the terminal
        clear_terminal();
        printf("Decimal places for results (0-4): "); //Ask the user how many decimal places they want to use for results
        while(scanf(" %i", &decimals) < 1 || decimals < 0 || decimals > 4){//Make sure they enter a valid number between 0 and 4
            printf("Enter 0, 1, 2, 3 or 4: ");
            flush_input();
        }
        printf("\nResults will now show %i decimal places.\n", decimals);//Print out their selection
        break;
    }
    //Default option to prompt them again if they dont choose 1-6
    default:{
        clear_terminal();
        printf("ERROR 80085: Invalid input: Select option 1 - 6\n\n"); //haha funny error message, seriously though, follow the prompt
        flush_input();
        break;
    }
    }
}
    return 0;
}

//defining Functions
/******************************************************************************
Function: Clear Terminal
Coder: Avinash Katiyar (Stack Overflow)
Date:2011 - 10 - 05
Purpose: A function designed to clear the terminal output
Credit: https://stackoverflow.com/questions/2347770/how-do-you-clear-the-console-screen-in-c
*******************************************************************************/
void clear_terminal(){
    printf("\033[1;1H\x1b[2J"); //Printing out funny stuff to clear the terminal
}

/******************************************************************************
Function: Input Flushing
Coder: Claude - Check AI Ref Fig 1.
Date:2026 - 10 - 11
Purpose: An AI generated function to clear the inputs from the cache when given an
invalid input to a scanf.
*******************************************************************************/
static void flush_input(void)
{
    int c;  /* Must be int (not char) so it can hold EOF, which is -1. */
 
    /* Keep consuming characters until we hit the end of the line or EOF. */
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Empty body: we only care about removing the characters. */
    }
}

/******************************************************************************
Function: Greater than 0
Coder: Mateo Muir
Date: 2026 - 10 - 15 (Might be wrong Im doing these comments later)
Purpose: A function to make sure a number is greater than 0.
*******************************************************************************/
int validate(float i){
    if(i <= 0){
        printf("Value must be greater than 0\n");
        return 1; //Returns 1 if its number is negative
    }
    else{
        return 0;//Returns 0 if number is positive
    }
}
