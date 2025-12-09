#ifndef PHYSISMART_H
#define PHYSISMART_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h> // Used for tolower function, ensuring compatibility

// --- 1. Dimensional Index Definitions (7 Base Dimensions) ---
#define DIM_COUNT 7
#define DIM_MASS 0       // [M]
#define DIM_LENGTH 1     // [L]
#define DIM_TIME 2       // [T]
#define DIM_CURRENT 3    // [I]
#define DIM_TEMP 4       // [Θ]
#define DIM_AMOUNT 5     // [N]
#define DIM_INTENSITY 6  // [J]

// --- 2. Structure Definitions ---

// Dimension_T: Stores the dimension of a physical quantity (powers of M, L, T, I, Θ, N, J)
typedef struct {
    int powers[DIM_COUNT]; 
} Dimension_T;

// Unit_T: Stores a convertible physical unit
typedef struct {
    char name[30];             // Full name (e.g., "Joule")
    char symbol[10];           // Symbol (e.g., "J")
    char dimension_name[30];   // Name of the physical quantity (e.g., "Energy")
    Dimension_T dim;           // The dimension structure
    double si_factor;          // Conversion factor to the base SI unit (e.g., 3600000 for 1 kWh to J)
} Unit_T;

// Constant_T: Stores a physical constant
typedef struct {
    char name[30];             // Full name (e.g., "Speed of Light")
    char symbol[10];           // Symbol (e.g., "c")
    double value;              // Numerical value
    char unit[15];             // Unit of the constant (e.g., "m/s")
} Constant_T;

// --- 3. Global Data Storage and Macros ---
#define MAX_UNITS 150
#define DB_FILENAME "units_db.txt" // Simple relative path for OnlineGDB

// Global arrays: Stores units and constants loaded from file (defined in dimensional.c)
extern Unit_T unit_database[MAX_UNITS];
extern int unit_count;
extern const Constant_T physical_constants[];
extern const int constant_count;


// --- 4. Function Prototypes ---

// Helper Functions
void to_lower_case(char *s);

// Core Logic (Dimensional Analysis and Conversion)
bool compare_dims(Dimension_T d1, Dimension_T d2);
Dimension_T multiply_dims(Dimension_T d1, Dimension_T d2);
Dimension_T divide_dims(Dimension_T d1, Dimension_T d2);
double convert_unit(const char* from_name, const char* to_name, double value);
char* format_dimension_output(Dimension_T dim, char* buffer);
Unit_T* find_unit(const char* name);
// Evaluates a unit expression (e.g., "kg*m/s^2") and determines its dimension and SI conversion factor
bool eval_unit_expression(const char* expr, Dimension_T* out_dim, double* out_si_factor, bool* factor_valid);
// Adds a new unit derived from an expression to the database
int derive_unit_from_expression(const char* name, const char* symbol, const char* dimension_name, const char* expr);
// Shows how a derived unit breaks down into base SI units
void show_derivation_chain_for_unit(const char* name_or_symbol);

// Menu and Main Flow
void run_menu_system(void);
void handle_unit_conversion(void);
void handle_dimensional_analysis(void);
void handle_knowledge_base(void);

// File and Database Management
int load_database(const char* filename);
int save_database(const char* filename);
void add_custom_unit(void);
void show_constants(void);

// Testing and Diagnostics
void run_unit_tests(void);

#endif // PHYSISMART_H