#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Jerry.h"


#define DEBUG
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// inner struct
struct Manage_Jerries {

    Planet** planet_array;
    Jerry** jerry_array;
    int number_of_planet;
    int number_of_jerry;


};

typedef struct Manage_Jerries Manage_Jerry;



//inner function declaration
Manage_Jerry init_dataset(int number_of_planet , int number_of_jerries,const char* file_name);
Jerry* find_jerry(Manage_Jerry manage, const char* name);
void upper(char *  string);
status delete_arrays(Manage_Jerry* main_manage);
Planet* find_planet(Manage_Jerry manage ,char* planet_name);



////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////


int main(int argc, const char * argv[]) {

    // check if we got less than 3 argument
    if (argc != 4) {
        printf("./ManageJerries <numberOfPlanets> <numberOfJerries> <configurationFile>");
        return 0;
    }

    // init the argument (won't fail because we checked first)
    int numberOfPlanets = atoi(argv[1]);
    int numberOfJerries = atoi(argv[2]);
    const char* configurationFile = argv[3];


    // create an object for all owr program
    Manage_Jerry main_manage = init_dataset(numberOfPlanets, numberOfJerries, configurationFile);




    if (main_manage.jerry_array == NULL || main_manage.planet_array == NULL) {delete_arrays(&main_manage); fprintf(stdout , " Problem Memory 1 \n"); exit(0);}

    //init inputs variables
    char init_input[BUFFER];
    char input[BUFFER];
    int numerical_input = -1;



    /////////////////////////////////////////////////////////////////////////////////////////////////////////
    /////////////////////////////////////////////////////////////////////////////////////////////////////////

    while (1) {

        //main menu
        printf("AW JEEZ RICK, what do you want to do now ? \n");
        printf("1 : Print all Jerries \n");
        printf("2 : Print all Planets \n");
        printf("3 : Add physical characteristic to Jerry \n");
        printf("4 : Remove physical characteristic from Jerry \n");
        printf("5 : Print Jerries by a planet \n");
        printf("6 : Print Jerries by a physical characteristic \n");
        printf("7 : Go home \n");




        /////////////////////////////////////////////////////////////////////////////////////////////////////////

        //gets numerical input from the user

        scanf("%s", input);

        if (strlen(input) != 1 || !isdigit(input[0])) {printf("RICK WE DON'T HAVE TIME FOR YOUR GAMES ! \n"); continue;}

        numerical_input = atoi(input);

        if (numerical_input < 1 || numerical_input > 7) {printf("RICK WE DON'T HAVE TIME FOR YOUR GAMES ! \n"); continue;}

        /////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////


        switch (numerical_input) {

            case 1: {   // print all jerries

                //go over jerry array and print every jerry
                for (int i = 0; i < main_manage.number_of_jerry; i++) {
                    print_jerry(main_manage.jerry_array[i]);
                }
                break;

            }

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////
            case 2: { // print all planet

                //  jo over planet array and print every planet
                for (int i = 0; i < main_manage.number_of_planet; i++) {
                    print_planet(main_manage.planet_array[i]);
                }
                break;

            }

            ////////////////////////////////////////////////////////////////////////////////////////////////////////////
            case 3: { // Add physical characteristic to Jerry


                printf("What is your Jerry's ID ? \n");

                // input from user
                char id[BUFFER];
                scanf("%s", id);


                // find pointer to jerry place in heap
                Jerry * jerry = find_jerry(main_manage, id);

                if (jerry == NULL) {printf("OH NO! I CAN'T FIND HIM RICK ! \n"); break;} //error msg

// -----------------------------------------------------------------------------------------------------------------------

                printf("What physical characteristic can you add to Jerry - %s ? \n", jerry->id);

                //input from user
                char name[BUFFER];
                scanf("%s", name);


                //activate function and print
                if (is_physical_criteria_exist_to_jerry(name, jerry) == true) {
                    upper(name); // convert to upper case
                    printf("RICK I ALREADY KNOW HIS %s ! \n", name);
                    break;
                }

// -----------------------------------------------------------------------------------------------------------------------

                printf("What is the value of his %s ? \n", name);

                // input from the user
                char value[BUFFER];
                scanf("%s", value);
                float val = atof(value);

                Physical_criteria* physical_criteria = create_physical_criteria(name, val); // create criteria

                if (physical_criteria == NULL) {delete_arrays(&main_manage) , fprintf(stdout , " Problem Memory 2 \n"); exit(0);} // check if criteria exist


                // add criteria to jerry
                status status = add_physical_criteria_to_jerry(physical_criteria, jerry);

                if (status == failure) {delete_arrays(&main_manage); fprintf(stdout , " Problem Memory 3 \n"); exit(0);} //fail msg

                print_jerry(jerry);

                break;
            }


// ////////////////////////////////////////////////////////////////////////////////////////////////////////////
            case 4: {//Remove physical characteristic from Jerry

                printf("What is your Jerry's ID ? \n");

                //input from the user
                char id2[BUFFER];
                scanf("%s", id2);

                Jerry * jerry = find_jerry(main_manage, id2);
                if (jerry == NULL) { printf("OH NO! I CAN'T FIND HIM RICK ! \n"); break;}

// -----------------------------------------------------------------------------------------------------------------------

                printf("What physical characteristic do you want to remove from Jerry - %s ? \n", id2);

                //input from the user
                char criteria_name[BUFFER];
                scanf("%s", criteria_name);


                // check if criteria exist
                if (is_physical_criteria_exist_to_jerry(criteria_name, jerry) == true) {

                    // if true delete criteria
                    if (delete_physical_criteria_from_jerry(criteria_name, jerry) == failure) {delete_arrays(&main_manage); fprintf(stdout , " Problem Memory 4 \n"); exit(0);}

                    print_jerry(jerry);

                    break;
                }

                upper(criteria_name); //we did not find
                printf("RICK I DON'T KNOW HIS %s ! \n", criteria_name); break;
            }
// ////////////////////////////////////////////////////////////////////////////////////////////////////////////


            case 5: {//Print Jerries by a planet

                printf("What planet is your Jerry from ? \n");


                // input from the user
                char planet_name[BUFFER];
                scanf("%s", planet_name);


                //find if planet exist
                Planet * there_is_a_planet = find_planet(main_manage, planet_name);



                if (there_is_a_planet == NULL) {
                    upper(planet_name);
                    printf("RICK I NEVER HEARD ABOUT %s ! \n", planet_name);
                    break;
                }

// -----------------------------------------------------------------------------------------------------------------------



                bool no_jerries_found = false;

                if (there_is_a_planet != NULL) {// if there is a planet go over all the jerries
                    //than compare the planet names and print the relevant jerries

                    for (int i = 0; i < main_manage.number_of_jerry; i++) {

                        if (strcmp(main_manage.jerry_array[i]->origin->planet->name , planet_name ) ==0) {

                            print_jerry(main_manage.jerry_array[i]);

                            no_jerries_found = true;
                        }
                    }
                }


                // if we did not found any jerry
                if (no_jerries_found == false) {

                    upper(planet_name);
                    printf("OH NO! I DON'T KNOW ANY JERRIES FROM %s ! \n", planet_name);
                    break;

                }

                break;
            }

// ////////////////////////////////////////////////////////////////////////////////////////////////////////////

            case 6: {//Print Jerries by a physical characteristic

                printf("What do you know about your Jerry ? \n");

                //input from the user
                char criteria_name[BUFFER];
                scanf("%s", criteria_name);
                int counter = 0;


                //from all the jerris find the jerries with our wanted criteria
                for (int i = 0; i < main_manage.number_of_jerry; i++) {

                    // if function exist print jerry
                    if (is_physical_criteria_exist_to_jerry(criteria_name, main_manage.jerry_array[i]) == true) {
                        print_jerry(main_manage.jerry_array[i]);
                        counter += 1;
                    }
                }
// -----------------------------------------------------------------------------------------------------------------------

                // if we did not found any jerry
                if (counter == 0) {
                    upper(criteria_name);
                    printf("OH NO! I DON'T KNOW ANY JERRY'S %s ! \n", criteria_name);
                }

                break;
            }

// ////////////////////////////////////////////////////////////////////////////////////////////////////////////

            case 7: {// go home

                delete_arrays(&main_manage);

                printf("AW JEEZ RICK, ALL THE JERRIES GOT FREE ! \n");

                exit(1);


            }
            }

        }


    return 0;
    }




///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////




//this part is for reading the file and insert everything into our ADT
Manage_Jerry init_dataset(int number_of_planet , int number_of_jerries, const char* file_name) {

   //work

    //create a null to control what we are getting back from the function and knowing if we succeed
    Manage_Jerry null = {NULL, NULL, -1, -1};


//work
    // our main struct
    Manage_Jerry main_manage;



    Manage_Jerry* main_manage_ptr = &main_manage; //pointer to our struct

	if (file_name == NULL) {fprintf(stdout , " file name is null \n"); return null;}

    FILE* file = fopen(file_name, "r"); //open file
    if (!file) {fprintf(stdout , " can'r open file \n"); return null;} //if fail, return null



    //create arrays for each type if fails delete the remaining arrays and return null
    main_manage.jerry_array = calloc(number_of_jerries,number_of_jerries * sizeof(Jerry*)); //create jerry pointer array

    if (!main_manage.jerry_array) {fclose(file); fprintf(stdout , " Problem Memory 5 \n"); return null;} //return null in did not work

    for (int i = 0; i < number_of_jerries; i++) {
        main_manage.jerry_array[i] = NULL;
    }



    main_manage.planet_array = calloc(number_of_planet,number_of_planet * sizeof(Planet*)); //create planet pointer array

    if (!main_manage.planet_array) {fclose(file); free(main_manage.jerry_array); fprintf(stdout , " Problem Memory 6 \n"); return null;}//return null if did not work and delete jerry and origin array


    for (int i = 0; i < number_of_planet; i++) {
        main_manage.planet_array[i] = NULL;
    }






//-------------------------------------------------------------------------------------------------------------------


    //variables init
    char line[BUFFER];
    main_manage.number_of_planet = 0;
    main_manage.number_of_jerry = 0;



    // bool
    bool yoyo = false;
    bool toto = false;



    while (fgets(line, sizeof(line), file) ) { //extarct line by line from file



        //allow to start insert planets
        if (strncmp(line, "Planets", 7) == 0) {yoyo = true; continue;}


        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


        // allow to insert jerries
        if (strncmp(line, "Jerries", 7) == 0) {

            if (main_manage.number_of_planet < number_of_planet) {

                fprintf(stdout , " Problem Number of planet dont match \n");
                delete_arrays(&main_manage);
                fclose(file);
                exit(0);

            }

            toto = true; yoyo = false; continue;
        }


        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        // insert planets
        if (yoyo ==  true && number_of_planet > main_manage.number_of_planet) {

            char* name = strtok(line, ",");
            float x = atof(strtok(NULL, ","));      //separate tokens and insert them into varibles
            float y = atof(strtok(NULL, ","));
            float z = atof(strtok(NULL, ","));


            if (name == NULL || strlen(name) == 0) {delete_arrays(main_manage_ptr); fclose(file); return null;}


            main_manage.planet_array[main_manage.number_of_planet] = create_planet(name, x, y, z); //create planet

            //check if planet was created else delete all arrays and return null
            if (main_manage.planet_array[main_manage.number_of_planet] == NULL || main_manage.planet_array[main_manage.number_of_planet]->name == NULL) {delete_arrays(main_manage_ptr); fclose(file); return null;} //if there is a failure release all the array and return null




            main_manage.number_of_planet += 1;



            continue;
        }

        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

        //add criteria to jerry
        if (toto == true && line[0] == '\t') { //time to add criteria

            char* name = strtok(line + 1, ":"); // separate tokens to variables
            float val = atof(strtok(NULL, ":"));

            Physical_criteria* physical_criteria = create_physical_criteria(name, val); // create criteria

            if (physical_criteria == NULL) {delete_arrays(&main_manage) , fprintf(stdout , " Problem Memory 7 \n"); exit(0);} // check if criteria exist



            status status = add_physical_criteria_to_jerry(physical_criteria, main_manage.jerry_array[main_manage.number_of_jerry - 1]);
            if (status == failure) {delete_arrays(main_manage_ptr); fclose(file); return null;} //if there is a failure release all the array and return null

            continue; // make sure that if it is a criteria it won't think it is a jerry

        }


        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


        // add jerry into the array
        if (toto == true && number_of_jerries > main_manage.number_of_jerry) {

            // separate our information
            char* id = strtok(line, ","); //separate viriables
            char* dim = strtok(NULL, ",");
            char* planet_name = strtok(NULL, ",");
            char* happy_char = strtok(NULL, ",");

            // convert happy to integer
            int happy = atoi(happy_char);



            if (happy < 0 || happy > 100) {fclose(file); fprintf(stdout , " Problem Happiness out of order \n"); delete_arrays(main_manage_ptr); exit(0);}


            //find pointer to planet

            if (planet_name == NULL) {delete_arrays(main_manage_ptr); fclose(file); return null;}
            Planet* planet_ptr = find_planet(main_manage, planet_name);



            // create origin
            Origin* origin;



            origin = create_origin(dim, planet_ptr);

            if (origin == NULL) {delete_arrays(main_manage_ptr); fclose(file); return null;} //if there is a failure release all the array and return null



            // create jerry
            Jerry* jerry = create_jerry(id, happy, origin);
            if (jerry == NULL) {delete_arrays(main_manage_ptr); fclose(file); return null;} //if there is a failure release all the array and return null



            // put jerry in the main array
            main_manage.jerry_array[main_manage.number_of_jerry] = jerry;


            main_manage.number_of_jerry += 1;

        }


        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

    }

    fclose(file);

    if (number_of_jerries > main_manage.number_of_jerry) { fprintf(stdout , " Problem Number of jerries don't match \n");delete_arrays(main_manage_ptr); exit(0);}

    return main_manage;


}


///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////////////////////////////

status delete_arrays(Manage_Jerry* main_manage) {//this function takes the main sturcture and delete all information from him

    if (main_manage) {//if there is a struct

        if (main_manage->jerry_array) {//if there is a jerry array

            for (int i = 0; i < main_manage->number_of_jerry; i++) {// go over every jerry and free all jerries
                if (main_manage->jerry_array[i]) {
                    status status_jerry = delete_jerry(main_manage->jerry_array[i]); //use destroy jerry func

                    if (status_jerry == failure) {return failure;}

                    main_manage->jerry_array[i] = NULL;
                }
            }
		free(main_manage->jerry_array); //free jerry array
        main_manage->jerry_array = NULL;
        }






        //-------------------------------------------------------------------------------------


        if (main_manage->planet_array) {//delete all planet from planet array

            for (int i = 0; i < main_manage->number_of_planet; i++) { //go over every planet and delete eith func
                if (main_manage->planet_array[i]) {
                    status status_planet = delete_planet(main_manage->planet_array[i]);

                    if (status_planet == failure) {return failure;}

                    main_manage->planet_array[i] = NULL;

                }
            }

		free(main_manage->planet_array); //free planet array
        main_manage->planet_array = NULL; //init pointer

        }

    }

    return success;

}


////////////////////////////////////////////////////////////////////////////////////////////////////////////
Jerry* find_jerry(Manage_Jerry manage, const char* name) {

    if (manage.jerry_array == NULL || name == NULL) {return NULL;} //if there is no jerry array

    //go over every jerry in jerry array and compare names if we point we return pointer to jerry
    for (int i = 0; i < manage.number_of_jerry; i++) {

        if (manage.jerry_array[i]) {
            if (strcmp(manage.jerry_array[i]->id , name) == 0) {
                return manage.jerry_array[i];
            }
        }
    }

    return NULL;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
Planet* find_planet(Manage_Jerry manage ,char* planet_name) {

    if (planet_name == NULL || manage.planet_array == NULL) {return NULL;} //check if input is valid

    for (int i = 0; i < manage.number_of_planet; i++) {//go over every planet in the planet array and compare by name

        if (manage.planet_array[i] && manage.planet_array[i]->name) {
            if (strcmp(planet_name, manage.planet_array[i]->name) == 0) {

                return manage.planet_array[i]; //if we find him return
            }
        }
    }

    return NULL; //we did not find the planet
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////
void upper(char *  string) { //convert lower case to upper

    int len = strlen(string);

    for (int i = 0; i < len ; i++) { //go over every char and transform to upper case
        char temp = string[i];
        string[i] = toupper(temp);

    }
}

////////////////////////////////////////////////////

