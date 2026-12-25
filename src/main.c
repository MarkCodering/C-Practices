/**
 * @file main.c
 * @brief Main entry point for the C-Practices project.
 *
 * Demonstrates the use of URL reachability checking utilities.
 * Can be extended for Ollama LLM integration.
 */

#include <stdio.h>
#include "call_llm.h"

int main(void)
{
    /* Example URLs to check */
    const char *urls[] = {
        "https://www.example.com",
        "https://www.github.com",
        "https://www.invalid.example"
    };

    size_t numUrls = sizeof(urls) / sizeof(urls[0]);

    printf("C-Practices: URL Reachability Check\n");
    printf("===================================\n\n");

    for (size_t i = 0; i < numUrls; i++) {
        int result = isReachable(urls[i]);

        if (result == 0) {
            printf("✓ %s is reachable.\n", urls[i]);
        } else {
            printf("✗ %s is not reachable.\n", urls[i]);
        }
    }

    printf("\n");

    return 0;
}