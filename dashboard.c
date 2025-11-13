#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Use correct headers for sleep function depending on OS
#ifdef _WIN32
    #include <windows.h>
    #define SLEEP(seconds) Sleep(seconds * 1000)
    #define CLEAR_SCREEN() system("cls")
#else
    #include <unistd.h>
    #define SLEEP(seconds) sleep(seconds)
    #define CLEAR_SCREEN() system("clear")
#endif

// --- SIMULATED DATA SOURCES ---
const char* cities[] = {"New York", "London", "Tokyo", "Sydney"};
const char* conditions[] = {"Sunny", "Cloudy", "Rainy", "Partly Cloudy"};

typedef struct {
    char ticker[5];
    float price;
    float change;
} Stock;

// --- SIMULATION FUNCTIONS ---
void get_fake_weather(char* city_out, char* condition_out, int* temp_out) {
    strcpy(city_out, cities[rand() % 4]);
    strcpy(condition_out, conditions[rand() % 4]);
    *temp_out = 20 + (rand() % 15); // Temp between 20-34 C
}

void update_fake_stocks(Stock stocks[], int count) {
    for (int i = 0; i < count; i++) {
        // Change is a random value between -2.5 and +2.5
        float random_change = ((float)rand() / (float)RAND_MAX) * 5.0f - 2.5f;
        stocks[i].change = random_change;
        stocks[i].price += random_change;
        if (stocks[i].price < 10.0f) stocks[i].price = 10.0f; // Prevent stocks from crashing too low
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));
    
    // Initialize our fake stocks
    Stock stocks[3] = {
        {"TECH", 150.75, 0.0},
        {"FIN", 450.20, 0.0},
        {"HLTH", 88.50, 0.0}
    };
    
    while (1) {
        // Get new fake data for this loop iteration
        char city[20], condition[20];
        int temp;
        get_fake_weather(city, condition, &temp);
        update_fake_stocks(stocks, 3);

        // --- Display the Dashboard ---
        CLEAR_SCREEN();
        printf("======================================\n");
        printf("     Real-Time (Simulated) Dashboard\n");
        printf("======================================\n\n");

        printf("--- Global Weather ---\n");
        printf("Location : %-15s\n", city);
        printf("Condition: %-15s\n", condition);
        printf("Temp     : %d C\n\n", temp);

        printf("--- Stock Market ---\n");
        printf("TICKER | PRICE    | CHANGE\n");
        printf("--------------------------------------\n");
        for (int i = 0; i < 3; i++) {
            printf("%-6s | %-8.2f | %+.2f\n", stocks[i].ticker, stocks[i].price, stocks[i].change);
        }
        
        printf("\n======================================\n");
        printf("Updating in 3 seconds... (Press Ctrl+C to exit)\n");

        SLEEP(3);
    }

    return 0;
}