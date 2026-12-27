#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "bureau_store.h"

#define PATH "test-bureau.txt"

static bureau_vote station(const char *id, const char *capacity)
{
    bureau_vote b;
    bureau_field(b.ID_bureau_vote, id);
    bureau_field(b.municipalite, "Ariana");
    bureau_field(b.ecole, "Ecole1");
    bureau_field(b.num_salle, "1");
    bureau_field(b.cap_bureau_vote, capacity);
    bureau_field(b.observateur, "2");
    return b;
}

int main(void)
{
    bureau_vote list[8], found, b;
    char field[FIELD];
    remove(PATH);

    /* A first run has no file: nothing crashes. */
    assert(bureau_list(PATH, list, 8) == 0);
    assert(bureau_find(PATH, "A1", &found) == BUREAU_UNKNOWN);
    assert(bureau_remove(PATH, "A1") == BUREAU_UNKNOWN);
    b = station("A1", "300");
    assert(bureau_update(PATH, "A1", &b) == BUREAU_UNKNOWN);

    assert(bureau_add(PATH, &b) == BUREAU_OK);
    assert(bureau_add(PATH, &b) == BUREAU_DUPLICATE);
    b = station("B2", "250");
    assert(bureau_add(PATH, &b) == BUREAU_OK);
    assert(bureau_list(PATH, list, 8) == 2);
    assert(bureau_list(PATH, list, 1) == 1);

    assert(bureau_find(PATH, "B2", &found) == BUREAU_OK);
    assert(strcmp(found.cap_bureau_vote, "250") == 0);

    b = station("B2", "400");
    assert(bureau_update(PATH, "B2", &b) == BUREAU_OK);
    bureau_find(PATH, "B2", &found);
    assert(strcmp(found.cap_bureau_vote, "400") == 0);
    b = station("A1", "400");
    assert(bureau_update(PATH, "B2", &b) == BUREAU_DUPLICATE);
    b = station("Z9", "1");
    assert(bureau_update(PATH, "Z9", &b) == BUREAU_UNKNOWN);

    /* Removing the last station is a success; an unknown one is not. */
    assert(bureau_remove(PATH, "Z9") == BUREAU_UNKNOWN);
    assert(bureau_remove(PATH, "A1") == BUREAU_OK);
    assert(bureau_remove(PATH, "B2") == BUREAU_OK);
    assert(bureau_list(PATH, list, 8) == 0);

    assert(bureau_field(field, "") == BUREAU_EMPTY);
    assert(bureau_field(field, "two words") == BUREAU_SPACES);
    assert(bureau_field(field, "abcdefghijklmnopqrstuvwxyz0123456789") == BUREAU_TOO_LONG);
    b = station("C3", "many");
    assert(bureau_add(PATH, &b) == BUREAU_NOT_NUMBER);

    remove(PATH);
    puts("all store tests passed");
    return 0;
}
