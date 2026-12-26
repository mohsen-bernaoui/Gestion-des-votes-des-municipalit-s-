# Gestion des votes des municipalités

A first-year C project with a GTK 2 interface (laid out in Glade) for managing polling stations: add, list, search, edit and delete them. Data is kept in a plain text file.

On Debian or Ubuntu, with `gcc`, `pkg-config` and `libgtk2.0-dev`:

```bash
cd work/src
gcc -w -o votes *.c $(pkg-config --cflags --libs gtk+-2.0) -export-dynamic -I. \
  -DPACKAGE_LOCALE_DIR='""' -DPACKAGE_DATA_DIR='"/usr/share"' -DGETTEXT_PACKAGE='"work"' -DPACKAGE='"work"'
./votes
```

It compiles; GTK 2 is obsolete and the interface has not been re-tested. Generated autotools files are kept as they were.
