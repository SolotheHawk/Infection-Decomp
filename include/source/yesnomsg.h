// yesnomsg.h -- the yes and no of a dialog, file-static in every unit that includes this header, as
// namemsg.h's messages are
//
// Invented file name. The debug info records these with deskmsg.h's and cardmsg.h's in the same units, so
// retail had them in one header; they are apart here because the data check looks a string a unit never
// uses up in another unit's copy.

#ifndef YESNOMSG_H
#define YESNOMSG_H

static char *STR_YES = "YES";
static char *STR_NO = "NO";

#endif // YESNOMSG_H
