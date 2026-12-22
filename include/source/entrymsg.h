// entrymsg.h -- the name-entry screen's own messages, file-static in the
// unit that includes this header, as namemsg.h's messages are
//
// Invented file name. The debug info records these with namemsg.h's in the
// same units, so retail had them in one header; they are apart here because
// only NameEntry.cpp uses them, and the data check looks a string a unit never
// uses up in another unit's copy.

#ifndef ENTRYMSG_H
#define ENTRYMSG_H

static char *STR_YES_J = "YES\0\0";
static char *STR_NO_J = "NO\0\0";
// Shift-JIS: "please enter the reading"
static char *STR_WARNING = "\211\271\223\307\202\335\223\374\227\315\202\265\202\304\202\255\202\276\202\263\202\242\0\0";
static char *STR_ENTER2 = "";
static char *STR_ALLNAME_RESET = "Start from previous field.\0\0";
static char *STR_AFFIRMATION2 = "Registering name.\0Proceed?\0";
static char *STR_ENTRY_NAME = "Your Name\0\0";
static char *STR_ENTRY_GAME_NAME = "Character Name\0\0";

// the three titles of the name preview, the current field's one highlighted
static char *NameInfoBlock[3] =
{
    "#G\0User Name\0Character Name\0",
    "\0#GUser Name\0Character Name\0",
    "\0User Name\0#GCharacter Name\0",
};

#endif // ENTRYMSG_H
