/* Polling stations kept in a text file, one per line, fields separated by spaces.
   No GTK here, so it can be tested on its own. */
#ifndef BUREAU_STORE_H
#define BUREAU_STORE_H

#define FIELD 30
#define BUREAU_MAX 1000

typedef struct bureau_vote {
    char ID_bureau_vote[FIELD];
    char municipalite[FIELD];
    char ecole[FIELD];
    char num_salle[FIELD];
    char cap_bureau_vote[FIELD]; /* voters the station can take */
    char observateur[FIELD];     /* number of observers */
} bureau_vote;

typedef enum {
    BUREAU_OK,
    BUREAU_EMPTY,      /* a field is missing */
    BUREAU_SPACES,     /* a field holds a space, which would break the file */
    BUREAU_NOT_NUMBER, /* capacity or observers is not a whole number */
    BUREAU_TOO_LONG,
    BUREAU_DUPLICATE,
    BUREAU_UNKNOWN,
    BUREAU_FILE_ERROR
} bureau_result;

/* Copies text into a field, or says why it cannot be stored. */
bureau_result bureau_field(char field[FIELD], const char *text);
bureau_result bureau_check(const bureau_vote *b);
const char *bureau_message(bureau_result result);

bureau_result bureau_add(const char *path, const bureau_vote *b);
bureau_result bureau_find(const char *path, const char *id, bureau_vote *out);
bureau_result bureau_update(const char *path, const char *id, const bureau_vote *b);
bureau_result bureau_remove(const char *path, const char *id);
/* Reads up to max stations and returns how many. A missing file holds none. */
int bureau_list(const char *path, bureau_vote *out, int max);

#endif
