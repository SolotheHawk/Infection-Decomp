// deskmsg.h -- the desktop windows' messages: file-static in every unit that
// includes this header, as namemsg.h's are
//
// Invented file name: the debug info records these statics in the same units as
// namemsg.h's but not the header that defines them.
//
// Each message is a run of NUL-terminated lines ended by an empty one.

#ifndef DESKMSG_H
#define DESKMSG_H

// the sound and movie player
static char *STR_STR_MODE = "Movie Mode";
static char *STR_SND_MODE = "Sound Mode";
static char *STR_STR_LOCK =
    "#YClear the game#W\0for #YVol.\0#W movies.\0Watch movies \0you've obtained.\0Change desktop \0"
    "music.\0???\0#YClear the game#W.\0Cannot be used in\0Parody Mode.\0";

// the mailer
static char *STR_YES = "YES";
static char *STR_NO = "NO";
static char *STR_NORES = "Don't reply";
static char *STR_SEND_COMP = "Reply sent.";
static char *STR_SEL_REMAIL = "Choose reply e-mail.";
static char *STR_SEND_MAIL = "Send e-mail?\0\0";
static char *STR_NEWMAIL = "You have new mail.\0\0";
static char *STR_MAIL = "You have \0 new mail.\0No new mail.\0 new mails.\0";

#endif // DESKMSG_H
