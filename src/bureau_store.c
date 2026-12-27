#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include "bureau_store.h"

#define LINE 256

bureau_result bureau_field(char field[FIELD], const char *text)
{
    field[0] = '\0';
    if (text == NULL || text[0] == '\0')
        return BUREAU_EMPTY;
    if (strlen(text) >= FIELD)
        return BUREAU_TOO_LONG;
    for (const char *c = text; *c; c++)
        if (isspace((unsigned char)*c))
            return BUREAU_SPACES;
    strcpy(field, text);
    return BUREAU_OK;
}

static int is_number(const char *text)
{
    for (const char *c = text; *c; c++)
        if (!isdigit((unsigned char)*c))
            return 0;
    return text[0] != '\0';
}

bureau_result bureau_check(const bureau_vote *b)
{
    if (!b->ID_bureau_vote[0] || !b->municipalite[0] || !b->ecole[0] ||
        !b->num_salle[0] || !b->cap_bureau_vote[0] || !b->observateur[0])
        return BUREAU_EMPTY;
    if (!is_number(b->cap_bureau_vote) || !is_number(b->observateur))
        return BUREAU_NOT_NUMBER;
    return BUREAU_OK;
}

const char *bureau_message(bureau_result result)
{
    switch (result) {
    case BUREAU_OK: return "Enregistre.";
    case BUREAU_EMPTY: return "Remplissez tous les champs.";
    case BUREAU_SPACES: return "Les champs ne peuvent pas contenir d'espaces.";
    case BUREAU_NOT_NUMBER: return "La capacite et le nombre d'observateurs sont des nombres.";
    case BUREAU_TOO_LONG: return "Un champ depasse 29 caracteres.";
    case BUREAU_DUPLICATE: return "Ce bureau de vote existe deja.";
    case BUREAU_UNKNOWN: return "Aucun bureau de vote avec cet ID.";
    default: return "Impossible de lire ou d'ecrire le fichier.";
    }
}

static int parse(const char *line, bureau_vote *b)
{
    return sscanf(line, "%29s %29s %29s %29s %29s %29s", b->ID_bureau_vote, b->municipalite,
                  b->ecole, b->num_salle, b->cap_bureau_vote, b->observateur) == 6;
}

static void write_line(FILE *f, const bureau_vote *b)
{
    fprintf(f, "%s %s %s %s %s %s\n", b->ID_bureau_vote, b->municipalite, b->ecole,
            b->num_salle, b->cap_bureau_vote, b->observateur);
}

int bureau_list(const char *path, bureau_vote *out, int max)
{
    char line[LINE];
    int count = 0;
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return 0;
    while (count < max && fgets(line, sizeof line, f))
        if (parse(line, &out[count]))
            count++;
    fclose(f);
    return count;
}

bureau_result bureau_find(const char *path, const char *id, bureau_vote *out)
{
    char line[LINE];
    bureau_vote b;
    bureau_result result = BUREAU_UNKNOWN;
    FILE *f = fopen(path, "r");
    if (f == NULL)
        return BUREAU_UNKNOWN;
    while (result != BUREAU_OK && fgets(line, sizeof line, f))
        if (parse(line, &b) && strcmp(b.ID_bureau_vote, id) == 0) {
            if (out != NULL)
                *out = b;
            result = BUREAU_OK;
        }
    fclose(f);
    return result;
}

bureau_result bureau_add(const char *path, const bureau_vote *b)
{
    bureau_result result = bureau_check(b);
    if (result != BUREAU_OK)
        return result;
    if (bureau_find(path, b->ID_bureau_vote, NULL) == BUREAU_OK)
        return BUREAU_DUPLICATE;
    FILE *f = fopen(path, "a");
    if (f == NULL)
        return BUREAU_FILE_ERROR;
    write_line(f, b);
    return fclose(f) == 0 ? BUREAU_OK : BUREAU_FILE_ERROR;
}

/* Copies the file, replacing the station with this id, or dropping it when b is NULL.
   The copy takes the original's place only once it is complete. */
static bureau_result rewrite(const char *path, const char *id, const bureau_vote *b)
{
    char line[LINE], copy[LINE];
    bureau_vote current;
    if (bureau_find(path, id, NULL) != BUREAU_OK)
        return BUREAU_UNKNOWN;
    snprintf(copy, sizeof copy, "%s.tmp", path);
    FILE *in = fopen(path, "r");
    FILE *out = fopen(copy, "w");
    if (in == NULL || out == NULL) {
        if (in) fclose(in);
        if (out) fclose(out);
        return BUREAU_FILE_ERROR;
    }
    while (fgets(line, sizeof line, in)) {
        if (parse(line, &current) && strcmp(current.ID_bureau_vote, id) == 0) {
            if (b != NULL)
                write_line(out, b);
        } else {
            fputs(line, out);
        }
    }
    fclose(in);
    if (fclose(out) != 0)
        return BUREAU_FILE_ERROR;
#ifdef _WIN32
    remove(path);
#endif
    return rename(copy, path) == 0 ? BUREAU_OK : BUREAU_FILE_ERROR;
}

bureau_result bureau_update(const char *path, const char *id, const bureau_vote *b)
{
    bureau_result result = bureau_check(b);
    if (result != BUREAU_OK)
        return result;
    if (strcmp(id, b->ID_bureau_vote) != 0 && bureau_find(path, b->ID_bureau_vote, NULL) == BUREAU_OK)
        return BUREAU_DUPLICATE;
    return rewrite(path, id, b);
}

bureau_result bureau_remove(const char *path, const char *id)
{
    return rewrite(path, id, NULL);
}
