#ifndef HELP_H
#define HELP_H

// Explains the menu options on the receiver itself: hold the encoder on an
// option to read what it does, rotate for the next one, click to go back.

const char *helpText(const char *label);
void helpDraw(const char *label, int index, int count);

#endif // HELP_H
