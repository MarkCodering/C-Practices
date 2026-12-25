/**
 * @file call_llm.c
 * @brief Implementation of LLM calling utilities and URL reachability checks.
 *
 * Provides functionality to check HTTP URL reachability and prepare
 * for Ollama LLM integration.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
#include "call_llm.h"

/**
 * @internal
 * @brief Callback function for libcurl to discard response data.
 *
 * The received data is not stored; only the transfer status matters.
 *
 * @param ptr Pointer to the data received (unused).
 * @param size Size of each element (unused).
 * @param nmemb Number of elements received (unused).
 * @param userdata User data pointer (unused).
 *
 * @return Always returns the number of bytes received.
 */
static size_t writeCallback(void *ptr, size_t size, size_t nmemb, void *userdata)
{
    (void)ptr;
    (void)userdata;
    (void)size;
    (void)nmemb;
    return nmemb;
}

/**
 * @brief Check if a URL is reachable via HTTP.
 *
 * Performs an HTTP GET request to the specified URL with a timeout of 10 seconds.
 * The function initializes the curl global state, performs the request, and
 * cleans up resources before returning the result.
 *
 * @param url Null-terminated string containing the URL to check.
 *            Must not be NULL or an empty string.
 *
 * @return 0 if the URL is reachable (HTTP transfer completed successfully),
 *         1 if the URL is unreachable or an error occurred.
 *
 * @retval CURLE_OK       - URL is reachable and response received
 * @retval CURLE_BAD_URL    - URL is malformed or NULL
 * @retval CURLE_OPERATION_TIMEOUTED - Request timed out after 10 seconds
 * @retval other          - Other libcurl errors (see curl_easy_strerror)
 *
 * @note This function handles all curl initialization and cleanup internally.
 *       The caller does not need to manage curl global state.
 *       User agent string is set to "ModernC/1.0" for identification.
 */
int isReachable(const char *url)
{
    if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK) {
        return 1;
    }

    if (!url || url[0] == '\0') {
        curl_global_cleanup();
        return 1;
    }

    const char *urlString = url;

    CURL *curl = curl_easy_init();

    if (!curl) {
        curl_global_cleanup();
        return 1;
    }

    /* Set the URL to fetch */
    curl_easy_setopt(curl, CURLOPT_URL, urlString);

    /* Set user agent for server identification */
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "ModernC/1.0");

    /* Set timeout to 10 seconds */
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

    /* Set callback to discard response body */
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);

    CURLcode result = curl_easy_perform(curl);

    if (result != CURLE_OK) {
        fprintf(stderr, "URL check error for %s: %s\n", urlString,
                curl_easy_strerror(result));
    }

    /* Always clean up resources */
    curl_easy_cleanup(curl);
    curl_global_cleanup();

    return result == CURLE_OK ? 0 : 1;
}