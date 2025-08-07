#include <stdio.h>
#include <Windows.h> //To provide Sleep()

//Text event structure, which game moves between
struct EventOption {
    int optionNum;
    int sourceEventNum; //Is this needed?
    int destinationEventNum;

    char optionText[1000];   //Pointer to option text; this is currently needed because of the function call passing array by reference
};

struct Event{
    int eventNum;           //Event number
    char promptText[1000];  //Event prompt text

    int nextEvent;         //Next event, if no options to provide player; default is 0
    struct EventOption optionsList[4];//Event player options

};

//Implement and fix dereference errors?
struct EventOption eventOptionBuilder (int optionNum, int sourceEventNum, int destinationEventNum, char optionText[1000]) {
    struct EventOption eventOption = {optionNum, sourceEventNum, destinationEventNum, optionText[1000]};
    return eventOption;
}

void hellOnEarthThisWillSuckToProgram() {}

int main() {

    //Hard coding introductory/demo events--convert these to JSON at some point
    struct Event e0 = {0, "Tonight, your walk home through the cemetery is different. The brisk wind cuts out, crickets and junebugs halt their performance, and all you can hear is a humming.",
                        0,
                        {
                            {0, e0.eventNum, 1, "Run out of the cemetery and all the way home."},
                            {1, e0.eventNum, 2, "Don't react, continue your meander through the cemetery path."},
                            {2, e0.eventNum, 3, "Stop and look for the source of the humming."}
                        }
                    };
        /*e0.optionsList[0] = eventOptionBuilder(0, e0.eventNum, 1, "Run out of the cemetery and all the way home.");
        e0.optionsList[1] = eventOptionBuilder(1, e0.eventNum, 2, "Don't react, continue your meander through the cemetery path.");
        e0.optionsList[2] = eventOptionBuilder(2, e0.eventNum, 3, "Stop and look for the source of the humming.");*/

    //NB! This event doesn't have any event options, instead segueing into the next joining event
    struct Event e1 = {1, "The humming lingers in your ears for a while, but your heavy breathing and staccato footfalls soon drown it out. Sometime before you reach your apartment, you hear the larks and katydids again, and the whistling wind.",
                        6
                    };
    
    struct Event e2 = {2, "The humming lingers in your ears, the only sound. Sometimes, it grows louder. Is it coming closer? Sometimes, it recedes.",
                        0,
                        {
                            {0, e2.eventNum, 3, "Look behind you."},
                            {1, e2.eventNum, 5, "Keep walking and exit the cemetery."}
                        }
                    };
                    
        /*e2.optionsList[0] = eventOptionBuilder(0, e2.eventNum, 3, "Look behind you.");
        e2.optionsList[1] = eventOptionBuilder(1, e2.eventNum, 5, "Keep walking and exit the cemetery.");*/

    struct Event e3 = {3, "The rows and rows of tombstones are broken up only by spire-like obelisks and lumpy crypts. The humming remains.",
                        0,
                        {
                            {0, e3.eventNum, 4, "Investigate a tombstone."},
                            {1, e3.eventNum, 4, "Investigate an obelisk."},
                            {2, e3.eventNum, 4, "Investigate a crypt."},
                            {3, e3.eventNum, 5, "Resume walking and exit the cemetery."}
                        }
                    };
        /*e3.optionsList[0] = eventOptionBuilder(0, e3.eventNum, 4, "Investigate a tombstone.");
        e3.optionsList[1] = eventOptionBuilder(1, e3.eventNum, 4, "Investigate an obelisk.");
        e3.optionsList[2] = eventOptionBuilder(2, e3.eventNum, 4, "Investigate a crypt.");
        e3.optionsList[3] = eventOptionBuilder(3, e3.eventNum, 5, "Resume walking and exit the cemetery.");*/

    //TODO: Make these event options change to "another" once the type of grave object has been investigated once already
    struct Event e4 = {4, "By faint moonlight, and pressing your fingers to the weathered stone, you make out a name: Catherine Iradescent, [More details.] A distant ancestor. The humming remains.",
                        0,
                        {
                            {0, e4.eventNum, 4, "Investigate a tombstone."},
                            {1, e4.eventNum, 4, "Investigate an obelisk."},
                            {2, e4.eventNum, 4, "Investigate a crypt."},
                            {3, e4.eventNum, 5, "Resume walking and exit the cemetery."}
                        }
                    };
        /*e4.optionsList[0] = eventOptionBuilder(0, e4.eventNum, 4, "Investigate a tombstone.");
        e4.optionsList[1] = eventOptionBuilder(1, e4.eventNum, 4, "Investigate an obelisk.");
        e4.optionsList[2] = eventOptionBuilder(2, e4.eventNum, 4, "Investigate a crypt.");
        e4.optionsList[3] = eventOptionBuilder(3, e4.eventNum, 5, "Resume walking and exit the cemetery.");*/

    //Optionless event
    struct Event e5 = {5, "The humming recedes, and the noise returns, somewhere between the wrought-iron gates of the cemetery and your apartment.",
                        6
                    };
        
    ///TBC...
    struct Event e6 = {6, "Your apartment is small, but its warmth quickly wards off the chill. As you discard your thick coat, pour yourself a reassuring glass of water, and sink into the old chesterfield, the experience in the cemetery seems almost comedic now. You chuckle softly at yourself.\nOf course, it's at that moment that the cup moves."
                        ,7                
    };

    printf("        *\n     \\\n      \\\n       \\\n        *-------*     *\n                 \\   /\n                  \\ /\n                   *\n");
    
    
    //TODO: MAKE THIS INTO A SELF-GROWING QUEUE? USE LINKED LIST STRUCTS
    struct Event masterEventList[7] = {e0, e1, e2, e3, e4, e5, e6};

    int location = 0;
    while (location <= 6) {
        
        //Print the event text
        printf("%s\n", masterEventList[location].promptText);

        if (masterEventList[location].nextEvent != 0) {
            location = masterEventList[location].nextEvent;
            Sleep(2000);
        } else {
            //Print event options
            //Calc list length; $50 this breaks for optionless events
            int length = sizeof(masterEventList[location].optionsList)/sizeof(masterEventList[location].optionsList[0]);
            for (int i = 0; i < length; i++) {
                printf("(%d) %s\n", i, masterEventList[location].optionsList[i].optionText);
            }

            int optionSelect;
            //Prompt player input
            printf("\nSelect your option:");
            //Read player input
            scanf("%d", &optionSelect);

            location = masterEventList[location].optionsList[optionSelect].destinationEventNum;
        }
    }

    printf("Thank you for playing! Enter any key to exit.");
    int i = 0;
    scanf("god be yet numb%d", &i);

    
    return 0;
}


//The light fantastic (Milton): https://en.wikipedia.org/wiki/L%27Allegro
