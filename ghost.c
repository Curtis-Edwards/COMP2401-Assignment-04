#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"


/**
 * @brief Dynamically allocates and initializes a new Ghost structure.
 *
 * @param ghost   Double pointer to a Ghost structure. The function will allocate memory
 *                and set *ghost to point to the new Ghost.
 * @param type    The type string to assign to the ghost (e.g., "Poltergeist").
 *
 * Initializes:
 *   - id (unique, auto-incremented from GHOST_INITIAL_ID)
 *   - type (copied from parameter)
 *   - likelihood = 0.0
 *   - room = NULL
 */
void ghost_create(Ghost* *ghost, const char* type) {
    static int next_id = GHOST_INITIAL_ID;
    *ghost = malloc(sizeof(Ghost));

    // validate input
    if (*ghost == NULL) {
        return;
    }

    strncpy((*ghost)->type, type, MAX_STR - 1);
    (*ghost)->likelihood = 0.0f;
    (*ghost)->room = NULL;
    (*ghost)->id = next_id++;
}

/**
 * @brief Prints a Ghost's details in a formatted, human-readable line.
 *
 * @param ghost   Pointer to the Ghost to print.
 *
 * Output includes:
 *   - ID (integer)
 *   - Type (string)
 *   - Likelihood (percentage with two decimal places)
 *   - Room name or "Unknown" if not assigned.
 */
void ghost_print(const Ghost* ghost) {
    // validate input
    if (ghost == NULL) {
        return;
    }

    const char *room_name;
    if (ghost->room != NULL) {
        room_name = ghost->room->name;
    } else {
        room_name = "Unknown";
    }

    printf("Ghost ID: %-5d | Type: %-12s | Likelihood: %-6.2f | Room: %-15s\n",
        ghost->id,
        ghost->type,
        ghost->likelihood,
        room_name
    );
}

/**
 * @brief Frees the memory associated with a Ghost structure.
 *
 * @param ghost   Double pointer to a Ghost structure.
 *
 * Behavior:
 *   - Frees the dynamically allocated Ghost.
 *   - Sets *ghost to NULL to avoid dangling pointers.
 */
void ghost_cleanup(Ghost* *ghost) {
    // validate input
    if (ghost == NULL || *ghost == NULL) {
        return;
    }

    free(*ghost);
    *ghost = NULL;
}

/**
 * @brief Initializes an empty GhostList.
 *
 * @param list   Pointer to the GhostList to initialize.
 *
 * Behavior:
 *   - Sets list->head and list->tail to NULL.
 *   - Prepares the list for use with push, print, and cleanup functions.
 */
void ghostlist_init(GhostList* list) {
    list->head = NULL;
    list->tail = NULL;
}

/**
 * @brief Appends a Ghost to the end of the GhostList.
 *
 * @param list    Pointer to the GhostList to modify.
 * @param ghost   Pointer to the Ghost to add to the list.
 *
 * Behavior:
 *   - Allocates a new GhostNode containing the provided Ghost pointer.
 *   - If the list is empty, both head and tail are set to the new node.
 *   - Otherwise, the new node is linked after the current tail and becomes the new tail.
 *   - Does not copy or free the Ghost itself — just stores its pointer.
 */
void ghostlist_push(GhostList* list, Ghost* ghost) {
    GhostNode* new_node = malloc(sizeof(GhostNode));
    // validate input
    if (!new_node) {
        return;
    }

    new_node->data = ghost;
    new_node->next = NULL;

    if (list->head == NULL) {
        list->head = new_node;
        list->tail = new_node;
    } else {
        list->tail->next = new_node;
        list->tail = new_node;
    }
}

/**
 * @brief Prints all Ghosts in the GhostList.
 *
 * @param list   Pointer to the GhostList to print.
 *
 * Behavior:
 *   - Iterates through each node in the list.
 *   - Uses ghost_print() to display each Ghost on a separate line.
 *   - Prints nothing if the list is empty.
 */
void ghostlist_print(const GhostList* list) {
    const GhostNode* current = list->head;

    // validate input
    if (!current) {
        printf("[No ghosts in the list]\n");
        return;
    }

    while (current) {
        ghost_print(current->data);
        current = current->next;
    }
}

/**
 * @brief Frees all nodes in a GhostList.
 *
 * @param list       Pointer to the GhostList to clean up.
 * @param free_data  If true, also frees each Ghost structure stored in the list.
 *
 * Behavior:
 *   - Frees all GhostNode structures.
 *   - Optionally frees each Ghost if free_data is true.
 *   - Sets head and tail to NULL after cleanup.
 *   - Safe to call on an empty list.
 */
void ghostlist_cleanup(GhostList* list, bool free_data) {
    GhostNode* current = list->head;
    GhostNode* next = NULL;

    while (current) {
        next = current->next;

        if (free_data && current->data) {
            ghost_cleanup(&current->data);
        }

        free(current);
        current = next;
    }

    list->head = NULL;
    list->tail = NULL;
}