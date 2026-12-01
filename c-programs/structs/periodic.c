/**************************************************************
* Quinn Helfand
* CSC-316
* Structs Lab 1 11/12/2026
* periodic.c
***************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NUMELEM 4
#define NUMTRONS 7

// class types
#define NONMETAL "Non Metal"
#define NOBLEGAS "Noble Gas"
#define ALKALIMETAL "Alkali Metal"
#define ALKALIEARTHMETAL "Alkali Earth Metal"
#define HALOGEN "Halogen"
#define TRANSITIONMETAL "Transition Metal"
#define METAL "Metal"
#define RAREEARTH "Rare Earth"

struct element {
    int atomicNum;
    char *name;
    char *symbol;
    char *elemClass;
    float weight;
    int shelltrons[NUMTRONS];
};

void printElement(struct element e) {

    printf("%3d    %-20s  %-3s    %-25s   %f\t", e.atomicNum, e.name, e.symbol, e.elemClass, e.weight);
    // string of shelltrons
    for (int i = 0; i < NUMTRONS; i++) {
        printf("%2d  ", *(e.shelltrons + i));
    }
    printf("\n");

}

int main(void)
{
    struct element eList[] = {
        {1, "Hydrogen", "H", NONMETAL, 1.00794, {1,0,0,0,0,0,0}},
        {2, "Helium", "He", NOBLEGAS, 4.002602, {2,0,0,0,0,0,0}},
        {3, "Lithium", "Li", ALKALIMETAL, 6.941, {2,1,0,0,0,0,0}},
        {4, "Beryllium" ,"Be", ALKALIEARTHMETAL, 9.012182, {2,2,0,0,0,0,0}},
    };

    for (int x = 0; x < NUMELEM; x++)
    {
        printElement(eList[x]);
    }

}

