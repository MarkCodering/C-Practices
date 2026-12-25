#ifndef CALL_LLM_H
#define CALL_LLM_H

/**
 * @file call_llm.h
 * @brief Interface for calling LLM from Ollama and URL utilities.
 *
 * This module provides functions for HTTP connectivity checks and
 * LLM interaction capabilities via Ollama.
 */

/**
 * @defgroup url_utils URL Reachability Utilities
 * @{
 * Functions for checking if URLs are reachable via HTTP.
 */

/**
 * @brief Check if a URL is reachable via HTTP.
 *
 * Performs an HTTP GET request to the specified URL with a timeout.
 * Useful for determining network connectivity and server availability.
 *
 * @param url Null-terminated string containing the URL to check.
 *           Must not be NULL or empty.
 *
 * @return 0 if the URL is reachable (CURLE_OK),
 *         1 if the URL is unreachable or an error occurred.
 *
 * @note Requires libcurl to be linked at compile time.
 *       Global curl state is initialized and cleaned up internally.
 *
 * @example
 * // Check if example.com is reachable
 * int result = isReachable("https://www.example.com");
 * if (result == 0) {
 *     printf("URL is reachable\n");
 * }
 * @}
 */
int isReachable(const char *url);

#endif /* CALL_LLM_H */