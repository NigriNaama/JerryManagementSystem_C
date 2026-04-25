//
// Created by Naama Nigri on 04/12/2024.
//


#include "Jerry.h"
#include "Defs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>


//create functions
/////////////////////////////////////////////////////////////////////////////////////////////////////////
Planet* create_planet(const char* name, float x, float y, float z) {

    Planet* planet = malloc(sizeof(Planet)); //create place for planet

    if (!planet) {fprintf(stdout , " Problem Memory 8 \n"); return NULL;} //if create place failes


    planet->name = malloc(strlen(name) + 1); //create place for planet name

    if (!planet->name) {free(planet); fprintf(stdout , " Problem Memory 9 \n"); return NULL;} //if create place failes

    strcpy(planet->name, name); //copy name to name in planet

	planet->name[strlen(name)] = '\0'; //make sure ot ends /0

    // x y z coordinate
    planet->x = x;
    planet->y = y;
    planet->z = z;

    return planet; //return planet
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
Origin* create_origin(const char* dimension, Planet* planet) {

    Origin* origin = malloc(sizeof(Origin)); //create origin

    if (!origin) {fprintf(stdout , " Problem Memory 10 \n"); return NULL;} //if it worked



    origin->dimension = malloc(strlen(dimension) + 1); //create place for dimension name

    if (!origin->dimension) {free(origin); fprintf(stdout , " Problem Memory 11 \n"); return NULL;} //if it worked else free origin

    strcpy(origin->dimension, dimension); //copy chars

	origin->dimension[strlen(dimension)] = '\0';// make sure it ends



    origin->planet = planet; //put pointer to planet

    origin->num_of_jerry_from_origin = 1;

    return origin; //return pointer to origin
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
Jerry* create_jerry(const char* id, int happy, Origin* origin) {

    Jerry* jerry = malloc(sizeof(Jerry)); //create jerry plane in heap

    if (!jerry) {fprintf(stdout , " Problem Memory 12 \n"); return NULL;} //if it dont works



    jerry->id = malloc(strlen(id) + 1); //place for id

    if (!jerry->id) {free(jerry); fprintf(stdout , " Problem Memory 13 \n"); return NULL;} //if it didnt work

    strcpy(jerry->id, id); //copy the id to her new place

	jerry->id[strlen(id)] = '\0'; // make sure that the end id /0

    jerry->happy = happy; //place happy

    jerry->origin = origin; //place origin

    jerry->physical_array = NULL;
    jerry->number_of_physical_criteria = 0;

    return jerry; //return pointer to jerry
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
Physical_criteria* create_physical_criteria(const char* name, float value) {

    Physical_criteria* physical_criteria;

    physical_criteria = malloc(sizeof(Physical_criteria));

    if (!physical_criteria) {fprintf(stdout , " Problem Memory 14 \n"); return NULL;}// if it did not work


    physical_criteria->name = malloc(strlen(name) + 1); // create place for criteria name

    if (!physical_criteria->name) {free(physical_criteria); fprintf(stdout , " Problem Memory 15 \n"); return NULL;} // if it did not worked

    strcpy(physical_criteria->name, name); //copy name

	physical_criteria->name[strlen(name)] = '\0'; //make sure that str ends /0


    physical_criteria->value = value; //transfer value


    return physical_criteria; //return pointer to Physical_criteria
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////


// add and delete function

status add_physical_criteria_to_jerry(Physical_criteria* physical_criteria, Jerry* jerry) {



    //handle the dynamic array

    if (jerry->number_of_physical_criteria == 0) {

        //if this is the first criteria
        Physical_criteria** physical_criteria_array = malloc(sizeof(Physical_criteria*));

        if (!physical_criteria_array){fprintf(stdout , " Problem Memory 16 \n"); return failure;} // if did not worked

        physical_criteria_array[0] = physical_criteria; //insert the criteria to the right place


        jerry->physical_array = physical_criteria_array; //put in jerry a pointer to the array
        jerry->number_of_physical_criteria += 1; //add criteria to count

        return success;

    }


    //realloc the array and making place of another criteria
    Physical_criteria** temp_dynamic_array = realloc(jerry->physical_array,(sizeof(Physical_criteria*) * (jerry->number_of_physical_criteria + 1)));

    if (!temp_dynamic_array) {free(physical_criteria->name); free(physical_criteria); fprintf(stdout , " Problem Memory 17 \n"); return failure;} //if it does not work free the criteria and return fail

    // insert the criteria to the array
    temp_dynamic_array[jerry->number_of_physical_criteria] = physical_criteria;

    jerry->physical_array = temp_dynamic_array; //insert the array

    jerry->number_of_physical_criteria += 1; // add to the number of criterias

    return success;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
status delete_physical_criteria_from_jerry(const char* name, Jerry* jerry) { //delete physical criteria from given jerry

    if (jerry->number_of_physical_criteria == 0) {return failure;} //if there is no criteria in jerry

    if (is_physical_criteria_exist_to_jerry(name, jerry) == false) {return failure;} // if criteria exist in jerry

    //check if this is his last criteria
    if (jerry->number_of_physical_criteria == 1) { //we want to erase the last criteria of jerry

      free(jerry->physical_array[0]->name);
      free(jerry->physical_array[0]);

      free(jerry->physical_array);
      jerry->physical_array = NULL;

      jerry->number_of_physical_criteria = 0;

      return success;


    }

    if (jerry->number_of_physical_criteria >= 2) {
    //create new physical array to transfer all criteria to him
    Physical_criteria** new_physical_array = malloc(sizeof(Physical_criteria*) * (jerry->number_of_physical_criteria - 1));

    if (!new_physical_array) {fprintf(stdout , " Problem Memory 18 \n"); return failure;} //if did not worked


    int index_count = 0; //init counter to handle index in new array


    for (int i = 0; i < jerry->number_of_physical_criteria; i++) { //transfer all criteria but the criteria that we want to delete

        //find the criteria and free her
        if (strcmp(jerry->physical_array[i]->name, name) == 0) {
          	 free(jerry->physical_array[i]->name);
           	free(jerry->physical_array[i]);
            continue;
        }

        //insert the ather criteria to the new array
        new_physical_array[index_count] = jerry->physical_array[i];

        index_count += 1;

    }


    free(jerry->physical_array); //free old array
    jerry->physical_array = new_physical_array; //add pointer to new array

    jerry->number_of_physical_criteria -= 1; //keep track of the count

    return success;
    }
return failure;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////

//helpful function


bool is_physical_criteria_exist_to_jerry(const char* name, Jerry* jerry) {

    if (jerry->number_of_physical_criteria == 0) {return false;} //if there is no criteria return false

    //go over all of jerry criteria and compare name
    for (int i = 0; i < jerry->number_of_physical_criteria; i++) {

        if (strcmp(jerry->physical_array[i]->name, name) == 0) {

            return true; //we find it
        }
    }
    return false; //we did not find it
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
status print_jerry(Jerry* jerry) {

    if (jerry == NULL) {return failure;}

    //print by the given format
    printf("Jerry , ID - %s : \n", jerry->id);
    printf("Happiness level : %d \n" , jerry->happy);
    printf("Origin : %s \n" , jerry->origin->dimension);
    printf("Planet : %s (%.2f,%.2f,%.2f) \n" , jerry->origin->planet->name, jerry->origin->planet->x,jerry->origin->planet->y, jerry->origin->planet->z );


    if (jerry->number_of_physical_criteria == 0) {return success;} //no criteria in gerry

    printf("Jerry's physical Characteristics available : \n");

    //go over all jerry criteria and print it by format
    for (int i = 0; i < jerry->number_of_physical_criteria; i++) {

        if (i == 0) {
            printf("\t%s : %.2f ", jerry->physical_array[i]->name, jerry->physical_array[i]->value);
            continue;
        }

        printf(", ");
        printf("%s : %.2f ", jerry->physical_array[i]->name, jerry->physical_array[i]->value);

    }
    printf("\n");
    return success;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
status print_planet(Planet* planet) { //print planet by format

    if (planet == NULL) {return failure;}

    printf("Planet : %s (%.2f,%.2f,%.2f) \n" , planet->name , planet->x, planet->y, planet->z);

    return success;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////
// delete functions

status delete_origin(Origin* origin) { //delete origin

    if (origin) { //if there is a origin and nor null

        if (origin->dimension) { //if there is dimantion and not null
            free(origin->dimension); // frre dimention name
            origin->dimension = NULL; //init pointer

        }

            origin->planet = NULL; //init pointer to planet

            free(origin); //free struct
            return success;

    }
    return failure;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
status delete_planet(Planet* planet) {

    if (planet) { //it there is a planet and not null

        if (planet->name) { //if there is a planet name and not null

            free(planet->name); //free planet name
            planet->name = NULL; //init pointer to name

        }

            free(planet); //free planet
            return success;

    }

    return failure;
}



/////////////////////////////////////////////////////////////////////////////////////////////////////////
status delete_jerry(Jerry* jerry) {

  if (jerry) {//if there is a jerry

        if (jerry->physical_array) { //if there is a jerry array

            for (int i = 0; i < jerry->number_of_physical_criteria; i++) { //go over every criteria in jerry free criteria with function

                if (jerry->physical_array[i]) {
                   status stat = delete_criteria(jerry->physical_array[i]);
                    if (stat == failure) {return failure;}
                }
            }
        }
        free(jerry->physical_array); //free criteria array
        jerry->physical_array = NULL; //init pointer

        if (jerry->id) { // if there is a id
            free(jerry->id); //free id
            jerry->id = NULL; //init pointer
        }

        if (jerry->origin) { // in there is a origin
            delete_origin(jerry->origin); //delete origin with function
            jerry->origin = NULL; //init pointer
        }


        free(jerry); //free jerry struct
        return success;
    }
    return failure;
}


/////////////////////////////////////////////////////////////////////////////////////////////////////////

status delete_criteria(Physical_criteria* criteria) {

    if (criteria) { //if there is a criteria

        if (criteria->name) { //delete and free criteria name

            free(criteria->name);
            criteria->name = NULL; //init pointer
        }

        free(criteria); // free criteria struct
        return success;
    }

    return failure;


}
/////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////////////////////////////////


