#include "physismart.h"

// --- Function Implementations ---

// Handles the unit conversion functionality, taking user input for value and units.
void handle_unit_conversion(void) {
    char from[30], to[30];
    double value, result;

    printf("\n--- Unit Converter ---\n");
    printf("Enter value to convert: ");
    if (scanf("%lf", &value) != 1) {
        printf("Invalid input for value.\n");
        // Clear input buffer
        while (getchar() != '\n'); 
        return;
    }

    printf("Enter Source Unit Name/Symbol (e.g., kWh or Newton): ");
    scanf("%29s", from);
    printf("Enter Target Unit Name/Symbol (e.g., Joule or lbf): ");
    scanf("%29s", to);

    // convert_unit handles case conversion and dimensional checks
    result = convert_unit(from, to, value);

    if (result != -1.0) {
        printf("\nRESULT:\n");
        printf("%.6lf %s = %.6lf %s\n", value, from, result, to);
    }
}

// Handles the dimensional analysis functionality, validating formulas of the form LHS=RHS.
void handle_dimensional_analysis(void) {
    char line[256];
    char buffer[256];
    printf("\n--- Dimensional Analysis Tool ---\n");
    printf("Enter Formula for Validation (LHS=RHS):\n> ");
    
    // Read the whole line
    if (!fgets(line, sizeof(line), stdin)) return;
    
    // Remove newline character
    char *nl = strchr(line, '\n'); if (nl) *nl = '\0';
    
    char temp[256]; strncpy(temp, line, sizeof(temp)); temp[255] = '\0';
    char *eq = strchr(temp, '=');
    
    // Check for '=' delimiter
    if (!eq) { printf("Error: Formula must contain an '=' sign.\n"); return; }
    
    // Split and prepare LHS and RHS strings
    *eq = '\0';
    char *lhs = temp;
    char *rhs = eq + 1;
    
    // Trim whitespace from LHS
    while (*lhs == ' ' || *lhs == '\t') lhs++;
    char *lend = lhs + strlen(lhs);
    while (lend > lhs && (*(lend-1) == ' ' || *(lend-1) == '\t')) { *(lend-1) = '\0'; lend--; }
    
    // Trim whitespace from RHS
    while (*rhs == ' ' || *rhs == '\t') rhs++;
    char *rend = rhs + strlen(rhs);
    while (rend > rhs && (*(rend-1) == ' ' || *(rend-1) == '\t')) { *(rend-1) = '\0'; rend--; }
    
    // Get LHS dimension from database (LHS must be a known unit/name)
    Unit_T *lhs_unit = find_unit(lhs);
    if (!lhs_unit) { printf("Error: Left Hand Side name '%s' not found in database.\n", lhs); return; }
    
    Dimension_T dim_lhs = lhs_unit->dim;
    
    // Evaluate RHS unit expression
    Dimension_T dim_rhs; double f = 0.0; bool fv = false;
    if (!eval_unit_expression(rhs, &dim_rhs, &f, &fv)) { printf("Error: Invalid RHS expression or unit not found.\n"); return; }
    
    // Compare dimensions
    if (compare_dims(dim_lhs, dim_rhs)) {
        printf("\nSUCCESS: Formula is dimensionally consistent.\n");
    } else {
        printf("\nFAILURE: Dimension Mismatch!\n");
        printf("  LHS (%s): %s\n", lhs, format_dimension_output(dim_lhs, buffer));
        printf("  RHS: %s\n", format_dimension_output(dim_rhs, buffer));
    }
}

// Handles the Physical Knowledge Base menu (constants, unit management, save/load).
void handle_knowledge_base(void) {
    int choice;
    do {
        printf("\n--- Physical Knowledge Base ---\n");
        printf("1. Query Physical Constants\n");
        printf("2. Add Custom Unit\n");
        printf("3. Derive Unit From Formula\n");
        printf("4. Show Derivation Chain\n");
        printf("5. Save Unit Database to file (%s)\n", DB_FILENAME);
        printf("6. Return to Main Menu\n");
        printf("Enter choice (1-6): ");
        if (scanf("%d", &choice) != 1) {
            choice = 0;
            // Clear input buffer
            while (getchar() != '\n');
        }

        switch (choice) {
            case 1: show_constants(); break;
            case 2: add_custom_unit(); break;
            case 3: {
                char name[30], symbol[10], dimname[30], expr[256];
                printf("Enter Unit Name: "); scanf("%29s", name);
                printf("Enter Unit Symbol: "); scanf("%9s", symbol);
                printf("Enter Dimension Name: "); scanf("%29s", dimname);
                printf("Enter Formula (e.g., kg*m/s^2): ");
                // Clear input buffer before reading expression line
                while (getchar() != '\n');
                if (!fgets(expr, sizeof(expr), stdin)) { printf("Error: Input.\n"); break; }
                char *nl = strchr(expr, '\n'); if (nl) *nl = '\0';
                int ok = derive_unit_from_expression(name, symbol, dimname, expr);
                if (ok) printf("SUCCESS: Derived unit added.\n"); else printf("Error: Could not derive unit from formula.\n");
                break;
            }
            case 4: {
                char query[30];
                printf("Enter Unit Name/Symbol: "); scanf("%29s", query);
                show_derivation_chain_for_unit(query);
                break;
            }
            case 5: {
                int saved = save_database(DB_FILENAME);
                printf("SUCCESS: %d units saved to %s.\n", saved, DB_FILENAME);
                break;
            }
            case 6: break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 6);
}

// Runs embedded unit tests (for diagnostics).
void run_unit_tests(void) {
    printf("\n--- Running Embedded Unit Tests ---\n");
    int failures = 0;
    char buffer[256];

    // --- T1: Dimensional Arithmetic Test (Force * Length = Energy) ---
    // F (M^1 L^1 T^-2) * L (L^1) -> E (M^1 L^2 T^-2)
    Dimension_T F = {{1, 1, -2, 0, 0, 0, 0}}; 
    Dimension_T L = {{0, 1, 0, 0, 0, 0, 0}}; 
    Dimension_T E_expected = {{1, 2, -2, 0, 0, 0, 0}}; 
    Dimension_T E_actual = multiply_dims(F, L);

    if (compare_dims(E_actual, E_expected)) {
        printf("[PASS] T1: F * L = Energy\n");
    } else {
        printf("[FAIL] T1: F * L. Expected: %s, Actual: %s\n", 
                format_dimension_output(E_expected, buffer), format_dimension_output(E_actual, buffer));
        failures++;
    }

    // --- T2: Conversion Precision Test (1 kWh to Joules) ---
    // Use lowercase names for consistency with find_unit
    double kWh_to_J = convert_unit("kwh", "joule", 1.0); 
    double J_expected = 3600000.0;

    if (fabs(kWh_to_J - J_expected) < 1e-9) {
        printf("[PASS] T2: 1 kWh to Joule conversion\n");
    } else {
        printf("[FAIL] T2: 1 kWh. Expected: %.0f, Got: %.2f\n", J_expected, kWh_to_J);
        failures++;
    }

    // --- T3: Dimensional Incompatibility Test (Joule vs Meter) ---
    // Should return -1.0 as dimensions mismatch
    double incompatible_test = convert_unit("joule", "meter", 1.0);
    if (incompatible_test == -1.0) {
        printf("[PASS] T3: Incompatible conversion check (Joule to Meter)\n");
    } else {
        printf("[FAIL] T3: Incompatible conversion check failed.\n");
        failures++;
    }
    
    printf("\n--- Test Summary: %d failures ---\n", failures);
}

// Runs the main menu system for user interaction.
void run_menu_system(void) {
    int choice;
    do {
        printf("\n\n=============== PhysiSmart Tool ===============\n");
        printf("1. Unit Converter\n");
        printf("2. Dimensional Analysis Tool\n");
        printf("3. Physical Knowledge Base\n");
        printf("4. Run Internal Tests (DIAGNOSTICS)\n");
        printf("5. Exit\n");
        printf("Enter choice (1-5): ");

        if (scanf("%d", &choice) != 1) {
            choice = 0; 
            // Clear input buffer on non-numeric input
            while (getchar() != '\n'); 
        } else {
            // Clear rest of the input buffer after successful read
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }

        switch (choice) {
            case 1: handle_unit_conversion(); break;
            case 2: handle_dimensional_analysis(); break;
            case 3: handle_knowledge_base(); break;
            case 4: run_unit_tests(); break;
            case 5: printf("Exiting application. Goodbye!\n"); break;
            default: printf("Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);
}

// Main entry point of the application.
int main(void) {
    printf("Starting PhysiSmart Tool...\n");

    // 1. Initialization: Load Database
    int loaded = load_database(DB_FILENAME);
    printf("Initialization complete. Loaded %d units from %s.\n", loaded, DB_FILENAME);

    // 2. Run the main menu system
    run_menu_system();

    return 0;
}