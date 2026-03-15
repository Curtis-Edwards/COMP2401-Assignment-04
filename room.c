#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "defs.h"

/**
 * @brief Dynamically allocates and initializes a new Room structure.
 *
 * @param room   Double pointer to a Room structure. The function allocates memory
 *               and sets *room to point to the new Room.
 * @param id     The unique ID to assign to the room.
 * @param name   The display name of the room (e.g., "Kitchen").
 *
 * Behavior:
 *   - Initializes the room’s ID and name fields.
 *   - Initializes the room’s internal GhostList using ghostlist_init().
 */
void room_create(Room** room, int id, const char* name) {
    *room = malloc(sizeof(Room));

    // validate input
    if (!*room) {
        return;
    }

    (*room)->id = id;
    strncpy((*room)->name, name, MAX_STR);
    ghostlist_init(&(*room)->ghosts);
}

/**
 * @brief Adds a Ghost to a Room’s ghost list in descending order of likelihood.
 *
 * @param room         Pointer to the Room to add the Ghost to.
 * @param ghost        Pointer to the Ghost being added.
 * @param likelihood   Likelihood value (as a percentage) associated with this room.
 *
 * Behavior:
 *   - Updates the Ghost’s room pointer to this room.
 *   - Updates the Ghost’s likelihood field.
 *   - Inserts the Ghost into the Room’s GhostList:
 *        • Sorted in descending order by likelihood.
 *        • If likelihoods are equal, the new Ghost is inserted before the existing ones.
 */
void room_add_ghost(Room* room, Ghost* ghost, float likelihood) {
    // validate input
    if (!room || !ghost) {
        return;
    }

    ghost->room = room;
    ghost->likelihood = likelihood;
 
    GhostNode* new_node = malloc(sizeof(GhostNode));

    if (!new_node) {
        return;
    }

    new_node->data = ghost;
    new_node->next = NULL;

    GhostNode** current = &room->ghosts.head;
    GhostNode* prev = NULL;

    // 3.9.3.a.
    while (*current && (*current)->data->likelihood > likelihood) {
        prev = *current;
        current = &((*current)->next);
    }

    // 3.9.3.b. 
    while (*current && (*current)->data->likelihood == likelihood) {
        prev = *current;
        current = &((*current)->next);
    }

    new_node->next = *current;

    if (prev == NULL)
        room->ghosts.head = new_node;
    else
        prev->next = new_node;

    // Update tail if added to the end
    if (new_node->next == NULL)
        room->ghosts.tail = new_node;
}

/**
 * @brief Prints all information about a Room.
 *
 * @param room   Pointer to the Room to print.
 *
 * Behavior:
 *   - Displays the room’s ID and name.
 *   - Prints all Ghosts in that room using ghostlist_print().
 *   - Formats output in a readable layout.
 */
void room_print(const Room* room) {
    // validate input
    if (!room) {
        return;
    }

    printf("Room %d: %s\n", room->id, room->name);
    printf("Ghosts:\n");
    ghostlist_print(&room->ghosts);
}

/**
 * @brief Frees all dynamic memory associated with a Room structure.
 *
 * @param room   Double pointer to a Room structure.
 *
 * Behavior:
 *   - Cleans up the Room’s internal GhostList (but does not free the Ghosts themselves).
 *   - Frees the Room structure.
 *   - Sets *room to NULL after freeing.
 */
void room_cleanup(Room** room) {
    // validate input
    if (!room || !*room) {
        return;
    }

    ghostlist_cleanup(&(*room)->ghosts, false);
    free(*room);
    *room = NULL;
}

/**
 * @brief Initializes a RoomArray structure.
 *
 * @param array  Pointer to the RoomArray to initialize.
 *
 * Behavior:
 *   - Sets array->size to 0.
 *   - Initializes each pointer in array->rooms[] to NULL.
 *   - Prepares the array to accept Room pointers via roomarray_add().
 */
void roomarray_init(RoomArray* array) {
    array->size = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        array->rooms[i] = NULL;
    }
}

/**
 * @brief Adds a Room pointer to the RoomArray.
 *
 * @param array  Pointer to the RoomArray to modify.
 * @param room   Pointer to the Room to add.
 *
 * Behavior:
 *   - If there is space (array->size < MAX_ROOMS), stores the room pointer
 *     at the next free index and increments array->size.
 *   - If the array is full, does not add the room and handles the condition
 *     gracefully (e.g., prints a warning).
 *   - Does not duplicate or free the Room; only stores the pointer.
 */
void roomarray_add(RoomArray* array, Room* room) {
    // validate input
    if (array->size >= MAX_ROOMS) {
        return;
    }

    array->rooms[array->size++] = room;
}

/**
 * @brief Prints all Rooms stored in a RoomArray.
 *
 * @param array  Pointer to the RoomArray to print.
 *
 * Behavior:
 *   - Iterates from index 0 to array->size - 1.
 *   - Calls room_print() for each stored Room pointer.
 *   - If the array is empty, prints a suitable message.
 */
void roomarray_print(const RoomArray* array) {
    // validate input
    if (array->size == 0) {
        return;
    }

    for (int i = 0; i < array->size; i++) {
        room_print(array->rooms[i]);
        printf("\n");
    }
}

/**
 * @brief Frees all Rooms contained in a RoomArray.
 *
 * @param array  Pointer to the RoomArray to clean up.
 *
 * Behavior:
 *   - Calls room_cleanup() for each non-NULL Room pointer stored in array->rooms[].
 *   - Sets array->size to 0 and clears any pointers as appropriate.
 *   - After this call, the RoomArray contains no allocated Room structures.
 */
void roomarray_cleanup(RoomArray* array) {
    for (int i = 0; i < array->size; i++) {
        room_cleanup(&array->rooms[i]);
    }
    array->size = 0;
}