#include <stdio.h>
#include <time.h>

/* Rates and limits for Case 34, Version D (UGX) */
const int TENT_RATE_LOW  = 120000;  /* 1 to 4 tents, per tent    */
const int TENT_RATE_HIGH = 100000;  /* 5 to 20 tents, per tent   */
const int CHAIR_RATE_1   = 1000;    /* 0 to 99 chairs, per chair */
const int CHAIR_RATE_2   = 800;     /* 100 to 299 chairs         */
const int CHAIR_RATE_3   = 600;     /* 300 to 1000 chairs        */
const int TRANSPORT_1    = 50000;   /* zone 1, within town       */
const int TRANSPORT_2    = 100000;  /* zone 2, up to 30 km       */
const int TRANSPORT_3    = 180000;  /* zone 3, over 30 km        */

int main(void)
{
    int tents, chairs, zone;
    int tent_rate, chair_rate, transport;
    int tent_hire, chair_hire, total;
    long receipt;

    printf("Tent and Chair Hire Calculator\n");
    printf("Client: A small events company\n");
    printf("Group number: 24\n\n");

    /* Each scanf returns 1 when it read a whole number.
       Anything else (for example letters) is rejected. */
    printf("Enter number of tents (0 to 20): ");
    if (scanf("%d", &tents) != 1)
    {
        printf("Rejected: Number of tents must be a whole number.\n");
        return 1;
    }
    if (tents < 0 || tents > 20)
    {
        printf("Rejected: Number of tents must be 0 to 20.\n");
        return 1;
    }

    printf("Enter number of chairs (0 to 1000): ");
    if (scanf("%d", &chairs) != 1)
    {
        printf("Rejected: Number of chairs must be a whole number.\n");
        return 1;
    }
    if (chairs < 0 || chairs > 1000)
    {
        printf("Rejected: Number of chairs must be 0 to 1000.\n");
        return 1;
    }

    printf("Enter distance zone (1, 2 or 3): ");
    if (scanf("%d", &zone) != 1)
    {
        printf("Rejected: Distance zone must be 1, 2 or 3.\n");
        return 1;
    }
    if (zone < 1 || zone > 3)
    {
        printf("Rejected: Distance zone must be 1, 2 or 3.\n");
        return 1;
    }

    if (tents == 0 && chairs == 0)
    {
        printf("Rejected: The order must have at least one tent or chair.\n");
        return 1;
    }

    /* Tent rate: the total number of tents sets the rate for every tent */
    if (tents == 0)
    {
        tent_rate = 0;
    }
    else if (tents <= 4)
    {
        tent_rate = TENT_RATE_LOW;
    }
    else
    {
        tent_rate = TENT_RATE_HIGH;
    }

    /* Chair rate: the total number of chairs sets the rate for every chair */
    if (chairs <= 99)
    {
        chair_rate = CHAIR_RATE_1;
    }
    else if (chairs <= 299)
    {
        chair_rate = CHAIR_RATE_2;
    }
    else
    {
        chair_rate = CHAIR_RATE_3;
    }

    /* Transport: once per order, by zone */
    switch (zone)
    {
        case 1:  transport = TRANSPORT_1; break;
        case 2:  transport = TRANSPORT_2; break;
        default: transport = TRANSPORT_3; break;
    }

    tent_hire  = tents * tent_rate;
    chair_hire = chairs * chair_rate;
    total      = tent_hire + chair_hire + transport;

    /* Extension 1: receipt number made from the clock (last 6 digits) */
    receipt = (long)time(NULL) % 1000000;

    printf("\n----- HIRE SLIP -----\n");
    printf("Receipt no: G24-%06ld\n", receipt);

    /* Extension 2: show the number and the rate used on each line */
    printf("%-14s %10d UGX   (%d tents at %d each)\n",
           "Tent hire:", tent_hire, tents, tent_rate);
    printf("%-14s %10d UGX   (%d chairs at %d each)\n",
           "Chair hire:", chair_hire, chairs, chair_rate);
    printf("%-14s %10d UGX   (zone %d)\n",
           "Transport:", transport, zone);
    printf("%-14s %10d UGX\n", "TOTAL:", total);

    printf("\nPress Enter to close...");
    getchar();
    getchar();
    return 0;
}
