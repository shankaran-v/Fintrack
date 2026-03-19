#include "../include/finance.h"

/* Simple hash: sum of (char * position) mod large prime */
static unsigned int simple_hash(const char *str) {
    unsigned int hash = 5381;
    while (*str)
        hash = ((hash << 5) + hash) + (unsigned char)(*str++);
    return hash;
}

/* ── First-time setup: create a PIN ── */
int auth_setup(void) {
    char pin1[16], pin2[16];

    printf(CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║       FIRST TIME SETUP               ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);
    printf(YELLOW "\n  No account found. Let's create one!\n\n" RESET);

    while (1) {
        printf(BOLD "  Create a 4-digit PIN: " RESET);
        if (!fgets(pin1, sizeof(pin1), stdin)) continue;
        pin1[strcspn(pin1, "\n")] = '\0';

        if (strlen(pin1) != 4) {
            printf(RED "  ⚠  PIN must be exactly 4 digits.\n" RESET);
            continue;
        }

        int valid = 1;
        for (int i = 0; i < 4; i++) {
            if (pin1[i] < '0' || pin1[i] > '9') { valid = 0; break; }
        }
        if (!valid) {
            printf(RED "  ⚠  PIN must contain digits only.\n" RESET);
            continue;
        }

        printf(BOLD "  Confirm your PIN : " RESET);
        if (!fgets(pin2, sizeof(pin2), stdin)) continue;
        pin2[strcspn(pin2, "\n")] = '\0';

        if (strcmp(pin1, pin2) != 0) {
            printf(RED "  ⚠  PINs do not match. Try again.\n" RESET);
            continue;
        }
        break;
    }

    unsigned int hashed = simple_hash(pin1);

    FILE *f = fopen(AUTH_FILE, "wb");
    if (!f) {
        printf(RED "  ⚠  Could not save auth file!\n" RESET);
        return 0;
    }
    fwrite(&hashed, sizeof(unsigned int), 1, f);
    fclose(f);

    printf(GREEN "\n  ✔  Account created! PIN saved securely.\n" RESET);
    return 1;
}

/* ── Login: verify PIN ── */
int auth_login(void) {
    FILE *f = fopen(AUTH_FILE, "rb");
    if (!f) return auth_setup();

    unsigned int stored_hash;
    fread(&stored_hash, sizeof(unsigned int), 1, f);
    fclose(f);

    int attempts = 3;
    char pin[16];

    printf(CYAN "\n  ╔══════════════════════════════════════╗\n");
    printf("  ║          SECURE LOGIN                ║\n");
    printf("  ╚══════════════════════════════════════╝\n" RESET);

    while (attempts > 0) {
        printf(BOLD "\n  Enter PIN (%d attempt%s left): " RESET,
               attempts, attempts > 1 ? "s" : "");

        if (!fgets(pin, sizeof(pin), stdin)) continue;
        pin[strcspn(pin, "\n")] = '\0';

        if (simple_hash(pin) == stored_hash) {
            printf(GREEN "\n  ✔  Access granted! Welcome back.\n" RESET);
            return 1;
        }
        attempts--;
        printf(RED "  ✘  Wrong PIN." RESET);
        if (attempts > 0)
            printf(YELLOW " Try again.\n" RESET);
    }

    printf(RED "\n  🔒  Too many failed attempts. Goodbye.\n" RESET);
    return 0;
}
