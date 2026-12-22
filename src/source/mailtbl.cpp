// mailtbl.cpp -- the desktop mailer's mail table: every mail, and the replies
// the player can send back
//
// ReMail: { mailFlg, title, from, line, sentence }
// MailTbl: { NO, reFlg, mailFlg, title, from, fromNO, line, sentence,
//              oneRes, twoRes }
// Non-ASCII text is Shift-JIS, written as escapes.

#include "source/mailtbl.h"

// __sinit_mailtbl.cpp: the static initializer the compiler makes

ccReMailData ReMail[294] =
{
    // 0
    {
        0,
        "Thanks",
        "#0",
        2,
        ""
    },
    // 1
    {
        0,
        "There's no need.",
        "#0",
        3,
        ""
    },
    // 2
    {
        0,
        "OK",
        "#0",
        2,
        ""
    },
    // 3
    {
        0,
        "In \x83\xa6 server",
        "#0",
        3,
        ""
    },
    // 4
    {
        0,
        "Got Virus Core",
        "#0",
        4,
        ""
    },
    // 5
    {
        0,
        "Nothing...",
        "#0",
        2,
        ""
    },
    // 6
    {
        0,
        "I hope so",
        "#0",
        4,
        ""
    },
    // 7
    {
        0,
        "I don't know",
        "#0",
        3,
        ""
    },
    // 8
    {
        0,
        "Yeah, later",
        "#0",
        3,
        ""
    },
    // 9
    {
        0,
        "Not right now...",
        "#0",
        2,
        ""
    },
    // 10
    {
        0,
        "I'm all right.",
        "#0",
        3,
        ""
    },
    // 11
    {
        0,
        "I don't know...",
        "#0",
        3,
        ""
    },
    // 12
    {
        0,
        "Thanks",
        "#0",
        3,
        ""
    },
    // 13
    {
        0,
        "Big Mistake",
        "#0",
        4,
        ""
    },
    // 14
    {
        0,
        "I'm all right",
        "#0",
        2,
        ""
    },
    // 15
    {
        0,
        "Not good...",
        "#0",
        3,
        ""
    },
    // 16
    {
        0,
        "Let's try our best",
        "#0",
        3,
        ""
    },
    // 17
    {
        0,
        "I'm beat...",
        "#0",
        3,
        ""
    },
    // 18
    {
        0,
        "Let's obey for now",
        "#0",
        4,
        ""
    },
    // 19
    {
        0,
        "Nothing we can do",
        "#0",
        4,
        ""
    },
    // 20
    {
        0,
        "Roger!",
        "#0",
        2,
        ""
    },
    // 21
    {
        0,
        "About time!",
        "#0",
        3,
        ""
    },
    // 22
    {
        0,
        "How about you?",
        "#0",
        5,
        ""
    },
    // 23
    {
        0,
        "Well sometimes...",
        "#0",
        5,
        ""
    },
    // 24
    {
        0,
        "Give it a try.",
        "#0",
        2,
        ""
    },
    // 25
    {
        0,
        "How about you?",
        "#0",
        2,
        ""
    },
    // 26
    {
        0,
        "Sophomore...?!",
        "#0",
        2,
        ""
    },
    // 27
    {
        0,
        "Wow!",
        "#0",
        5,
        ""
    },
    // 28
    {
        0,
        "You never told me!",
        "#0",
        3,
        ""
    },
    // 29
    {
        0,
        "I'm in 8th grade",
        "#0",
        2,
        ""
    },
    // 30
    {
        0,
        "Thank you",
        "#0",
        5,
        ""
    },
    // 31
    {
        0,
        "I'll try.",
        "#0",
        3,
        ""
    },
    // 32
    {
        0,
        "Beef Stew",
        "#0",
        4,
        ""
    },
    // 33
    {
        0,
        "Apple Pie",
        "#0",
        4,
        ""
    },
    // 34
    {
        0,
        "Beef Stew",
        "#0",
        2,
        ""
    },
    // 35
    {
        0,
        "Ginger Pork",
        "#0",
        2,
        ""
    },
    // 36
    {
        0,
        "You're a good cook",
        "#0",
        4,
        ""
    },
    // 37
    {
        0,
        "That's disgusting!",
        "#0",
        2,
        ""
    },
    // 38
    {
        0,
        "Sometimes...",
        "#0",
        5,
        ""
    },
    // 39
    {
        0,
        "When I was little...",
        "#0",
        2,
        ""
    },
    // 40
    {
        0,
        "Right Now?",
        "#0",
        4,
        ""
    },
    // 41
    {
        0,
        "Um...",
        "#0",
        3,
        ""
    },
    // 42
    {
        0,
        "Good to Have",
        "#0",
        7,
        ""
    },
    // 43
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 44
    {
        0,
        "Are you",
        "#0",
        2,
        ""
    },
    // 45
    {
        0,
        "What?",
        "#0",
        2,
        ""
    },
    // 46
    {
        0,
        "Really?",
        "#0",
        7,
        ""
    },
    // 47
    {
        0,
        "Real Name",
        "#0",
        2,
        ""
    },
    // 48
    {
        0,
        "Figure",
        "#0",
        4,
        ""
    },
    // 49
    {
        0,
        "Wow",
        "#0",
        2,
        ""
    },
    // 50
    {
        0,
        "That's",
        "#0",
        5,
        ""
    },
    // 51
    {
        0,
        "Vase?",
        "#0",
        2,
        ""
    },
    // 52
    {
        0,
        "Really?",
        "#0",
        2,
        ""
    },
    // 53
    {
        0,
        "Cooked",
        "#0",
        2,
        ""
    },
    // 54
    {
        0,
        "I like them too.",
        "#0",
        4,
        ""
    },
    // 55
    {
        0,
        "Octopus?",
        "#0",
        4,
        ""
    },
    // 56
    {
        0,
        "Huh?",
        "#0",
        2,
        ""
    },
    // 57
    {
        0,
        "Um..?",
        "#0",
        2,
        ""
    },
    // 58
    {
        0,
        "I'm in 8th grade.",
        "#0",
        6,
        ""
    },
    // 59
    {
        0,
        "Where do you live?",
        "#0",
        3,
        ""
    },
    // 60
    {
        0,
        "I hate all words...",
        "#0",
        2,
        ""
    },
    // 61
    {
        0,
        "I read",
        "#0",
        4,
        ""
    },
    // 62
    {
        0,
        "After you read it?",
        "#0",
        2,
        ""
    },
    // 63
    {
        0,
        "Favorite books",
        "#0",
        4,
        ""
    },
    // 64
    {
        0,
        "I see.",
        "#0",
        3,
        ""
    },
    // 65
    {
        0,
        "I heard",
        "#0",
        3,
        ""
    },
    // 66
    {
        0,
        "Swim?",
        "#0",
        3,
        ""
    },
    // 67
    {
        0,
        "I'm...",
        "#0",
        2,
        ""
    },
    // 68
    {
        0,
        "Malibu...",
        "#0",
        4,
        ""
    },
    // 69
    {
        0,
        "Everyday...",
        "#0",
        3,
        ""
    },
    // 70
    {
        0,
        "Mermaid...",
        "#0",
        3,
        ""
    },
    // 71
    {
        0,
        "Resistance",
        "#0",
        2,
        ""
    },
    // 72
    {
        0,
        "I hate it!",
        "#0",
        2,
        ""
    },
    // 73
    {
        0,
        "I love it",
        "#0",
        4,
        ""
    },
    // 74
    {
        0,
        "Sorry",
        "#0",
        3,
        ""
    },
    // 75
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 76
    {
        0,
        "Really?",
        "#0",
        3,
        ""
    },
    // 77
    {
        0,
        "...",
        "#0",
        5,
        ""
    },
    // 78
    {
        0,
        "New Flavors",
        "#0",
        2,
        ""
    },
    // 79
    {
        0,
        "Chocolate Flavored",
        "#0",
        5,
        ""
    },
    // 80
    {
        0,
        "I don't know",
        "#0",
        3,
        ""
    },
    // 81
    {
        0,
        "No Idea",
        "#0",
        3,
        ""
    },
    // 82
    {
        0,
        "Hate Yakitori",
        "#0",
        3,
        ""
    },
    // 83
    {
        0,
        "Don't eat that much",
        "#0",
        4,
        ""
    },
    // 84
    {
        0,
        "Miso",
        "#0",
        3,
        ""
    },
    // 85
    {
        0,
        "Soy Sauce",
        "#0",
        3,
        ""
    },
    // 86
    {
        0,
        "Don't know the movie",
        "#0",
        4,
        ""
    },
    // 87
    {
        0,
        "Might've heard...",
        "#0",
        4,
        ""
    },
    // 88
    {
        0,
        "!!",
        "#0",
        4,
        ""
    },
    // 89
    {
        0,
        "Really?",
        "#0",
        3,
        ""
    },
    // 90
    {
        0,
        "I'll watch it!",
        "#0",
        5,
        ""
    },
    // 91
    {
        0,
        "Summary",
        "#0",
        4,
        ""
    },
    // 92
    {
        0,
        "Really?",
        "#0",
        3,
        ""
    },
    // 93
    {
        0,
        "Okay...",
        "#0",
        2,
        ""
    },
    // 94
    {
        0,
        "Recent ones?",
        "#0",
        3,
        ""
    },
    // 95
    {
        0,
        "Artsy Films?",
        "#0",
        3,
        ""
    },
    // 96
    {
        0,
        "What is it about?",
        "#0",
        4,
        ""
    },
    // 97
    {
        0,
        "Last Weekend",
        "#0",
        3,
        ""
    },
    // 98
    {
        0,
        "What is it about?",
        "#0",
        3,
        ""
    },
    // 99
    {
        0,
        "Not Interested",
        "#0",
        3,
        ""
    },
    // 100
    {
        0,
        "Fantasy Novels",
        "#0",
        5,
        ""
    },
    // 101
    {
        0,
        "Fantasy...",
        "#0",
        3,
        ""
    },
    // 102
    {
        0,
        "Three Books!",
        "#0",
        4,
        ""
    },
    // 103
    {
        0,
        "No Way",
        "#0",
        3,
        ""
    },
    // 104
    {
        0,
        "?\?\?",
        "#0",
        3,
        ""
    },
    // 105
    {
        0,
        "My hobbies?",
        "#0",
        3,
        ""
    },
    // 106
    {
        0,
        "Jogging",
        "#0",
        2,
        ""
    },
    // 107
    {
        0,
        "Um...",
        "#0",
        4,
        ""
    },
    // 108
    {
        0,
        "Oh, I get it",
        "#0",
        3,
        ""
    },
    // 109
    {
        0,
        "Wow",
        "#0",
        3,
        ""
    },
    // 110
    {
        0,
        "Me Too",
        "#0",
        3,
        ""
    },
    // 111
    {
        0,
        "Net...",
        "#0",
        4,
        ""
    },
    // 112
    {
        0,
        "Marlo's Character",
        "#0",
        4,
        ""
    },
    // 113
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 114
    {
        0,
        "Actually",
        "#0",
        4,
        ""
    },
    // 115
    {
        0,
        "Real Marlo",
        "#0",
        4,
        ""
    },
    // 116
    {
        0,
        "Editor of?",
        "#0",
        8,
        ""
    },
    // 117
    {
        0,
        "Editor in Chief",
        "#0",
        3,
        ""
    },
    // 118
    {
        0,
        "Why",
        "#0",
        3,
        ""
    },
    // 119
    {
        0,
        "Editor in Chief...",
        "#0",
        4,
        ""
    },
    // 120
    {
        0,
        "Too bad",
        "#0",
        5,
        ""
    },
    // 121
    {
        0,
        "Impressions",
        "#0",
        4,
        ""
    },
    // 122
    {
        0,
        "Hey",
        "#0",
        3,
        ""
    },
    // 123
    {
        0,
        "Really",
        "#0",
        3,
        ""
    },
    // 124
    {
        0,
        "Hey",
        "#0",
        4,
        ""
    },
    // 125
    {
        0,
        "I see",
        "#0",
        3,
        ""
    },
    // 126
    {
        0,
        "You're good",
        "#0",
        4,
        ""
    },
    // 127
    {
        0,
        "Huh?",
        "#0",
        3,
        ""
    },
    // 128
    {
        0,
        "Really?",
        "#0",
        3,
        ""
    },
    // 129
    {
        0,
        "Unusual Weather",
        "#0",
        4,
        ""
    },
    // 130
    {
        0,
        "Unusual Weather",
        "#0",
        5,
        ""
    },
    // 131
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 132
    {
        0,
        "Swarms?",
        "#0",
        3,
        ""
    },
    // 133
    {
        0,
        "Movie?",
        "#0",
        3,
        ""
    },
    // 134
    {
        0,
        "Adventure Flick",
        "#0",
        4,
        ""
    },
    // 135
    {
        0,
        "Sick...",
        "#0",
        3,
        ""
    },
    // 136
    {
        0,
        "Ah...no",
        "#0",
        3,
        ""
    },
    // 137
    {
        0,
        "No Comment",
        "#0",
        4,
        ""
    },
    // 138
    {
        0,
        "What kind?",
        "#0",
        3,
        ""
    },
    // 139
    {
        0,
        "No",
        "#0",
        3,
        ""
    },
    // 140
    {
        0,
        "What is it like?",
        "#0",
        5,
        ""
    },
    // 141
    {
        0,
        "Not interested",
        "#0",
        3,
        ""
    },
    // 142
    {
        0,
        "Sounds interesting",
        "#0",
        3,
        ""
    },
    // 143
    {
        0,
        "I see",
        "#0",
        3,
        ""
    },
    // 144
    {
        0,
        "Digimon Cards...",
        "#0",
        4,
        ""
    },
    // 145
    {
        0,
        "Strong Cards",
        "#0",
        5,
        ""
    },
    // 146
    {
        0,
        "That might be true",
        "#0",
        3,
        ""
    },
    // 147
    {
        0,
        "Hmmm",
        "#0",
        3,
        ""
    },
    // 148
    {
        0,
        "Yeah it might be",
        "#0",
        3,
        ""
    },
    // 149
    {
        0,
        "I don't think so",
        "#0",
        3,
        ""
    },
    // 150
    {
        0,
        "That's not true",
        "#0",
        7,
        ""
    },
    // 151
    {
        0,
        "Really?",
        "#0",
        4,
        ""
    },
    // 152
    {
        0,
        "I don't know",
        "#0",
        4,
        ""
    },
    // 153
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 154
    {
        0,
        "Friendship",
        "#0",
        3,
        ""
    },
    // 155
    {
        0,
        "Tea...",
        "#0",
        3,
        ""
    },
    // 156
    {
        0,
        "No...",
        "#0",
        4,
        ""
    },
    // 157
    {
        0,
        "Surprising",
        "#0",
        4,
        ""
    },
    // 158
    {
        0,
        "Friends?",
        "#0",
        4,
        ""
    },
    // 159
    {
        0,
        "Piros",
        "#0",
        3,
        ""
    },
    // 160
    {
        0,
        "Yeah",
        "#0",
        5,
        ""
    },
    // 161
    {
        0,
        "Not Really",
        "#0",
        4,
        ""
    },
    // 162
    {
        0,
        "Really?",
        "#0",
        3,
        ""
    },
    // 163
    {
        0,
        "Yeah",
        "#0",
        5,
        ""
    },
    // 164
    {
        0,
        "Ambidextrous",
        "#0",
        5,
        ""
    },
    // 165
    {
        0,
        "Then",
        "#0",
        4,
        ""
    },
    // 166
    {
        0,
        "Cute",
        "#0",
        3,
        ""
    },
    // 167
    {
        0,
        "You don't mean...",
        "#0",
        3,
        ""
    },
    // 168
    {
        0,
        "Huh?",
        "#0",
        4,
        ""
    },
    // 169
    {
        0,
        "What about them?",
        "#0",
        3,
        ""
    },
    // 170
    {
        0,
        "Way of life?",
        "#0",
        3,
        ""
    },
    // 171
    {
        0,
        "Don't kiss up?",
        "#0",
        3,
        ""
    },
    // 172
    {
        0,
        "Food",
        "#0",
        3,
        ""
    },
    // 173
    {
        0,
        "Hamburger",
        "#0",
        3,
        ""
    },
    // 174
    {
        0,
        "Good enough!",
        "#0",
        3,
        ""
    },
    // 175
    {
        0,
        "Only three?",
        "#0",
        3,
        ""
    },
    // 176
    {
        0,
        "Beef Stew",
        "#0",
        3,
        ""
    },
    // 177
    {
        0,
        "Steak",
        "#0",
        4,
        ""
    },
    // 178
    {
        0,
        "Dog?",
        "#0",
        3,
        ""
    },
    // 179
    {
        0,
        "Please",
        "#0",
        5,
        ""
    },
    // 180
    {
        0,
        "Puppies",
        "#0",
        4,
        ""
    },
    // 181
    {
        0,
        "It follows you",
        "#0",
        5,
        ""
    },
    // 182
    {
        0,
        "You like dogs?",
        "#0",
        4,
        ""
    },
    // 183
    {
        0,
        "30 minutes!!",
        "#0",
        3,
        ""
    },
    // 184
    {
        0,
        "Uh-huh",
        "#0",
        4,
        ""
    },
    // 185
    {
        0,
        "Coolness",
        "#0",
        5,
        ""
    },
    // 186
    {
        0,
        "Sounds Like",
        "#0",
        3,
        ""
    },
    // 187
    {
        0,
        "Drunk",
        "#0",
        3,
        ""
    },
    // 188
    {
        0,
        "Wannabe",
        "#0",
        10,
        ""
    },
    // 189
    {
        0,
        "Fake",
        "#0",
        4,
        ""
    },
    // 190
    {
        0,
        "Badminton?",
        "#0",
        3,
        ""
    },
    // 191
    {
        0,
        "Thanks",
        "#0",
        3,
        ""
    },
    // 192
    {
        0,
        "Oh?",
        "#0",
        3,
        ""
    },
    // 193
    {
        0,
        "Too dry",
        "#0",
        5,
        ""
    },
    // 194
    {
        0,
        "Art",
        "#0",
        3,
        ""
    },
    // 195
    {
        0,
        "Art class",
        "#0",
        5,
        ""
    },
    // 196
    {
        0,
        "I see",
        "#0",
        4,
        ""
    },
    // 197
    {
        0,
        "...",
        "#0",
        3,
        ""
    },
    // 198
    {
        0,
        "I see",
        "#0",
        3,
        ""
    },
    // 199
    {
        0,
        "OK",
        "#0",
        3,
        ""
    },
    // 200
    {
        0,
        "Is that...",
        "#0",
        3,
        ""
    },
    // 201
    {
        0,
        "Man!",
        "#0",
        3,
        ""
    },
    // 202
    {
        0,
        "Thank you",
        "#0",
        4,
        ""
    },
    // 203
    {
        0,
        "Me as well",
        "#0",
        3,
        ""
    },
    // 204
    {
        0,
        "I see",
        "#0",
        3,
        ""
    },
    // 205
    {
        0,
        "School buses",
        "#0",
        3,
        ""
    },
    // 206
    {
        0,
        "Field Trip",
        "#0",
        5,
        ""
    },
    // 207
    {
        0,
        "...",
        "#0",
        3,
        ""
    },
    // 208
    {
        0,
        "You suck!",
        "#0",
        3,
        ""
    },
    // 209
    {
        0,
        "Me Too",
        "#0",
        5,
        ""
    },
    // 210
    {
        0,
        "Yeah...",
        "#0",
        5,
        ""
    },
    // 211
    {
        0,
        "But",
        "#0",
        3,
        ""
    },
    // 212
    {
        0,
        "Yeah really",
        "#0",
        2,
        ""
    },
    // 213
    {
        0,
        "The Incident",
        "#0",
        5,
        ""
    },
    // 214
    {
        0,
        "Yeah",
        "#0",
        5,
        ""
    },
    // 215
    {
        0,
        "Me too",
        "#0",
        5,
        ""
    },
    // 216
    {
        0,
        "Pretend",
        "#0",
        3,
        ""
    },
    // 217
    {
        0,
        "Well",
        "#0",
        3,
        ""
    },
    // 218
    {
        0,
        "Pretend",
        "#0",
        3,
        ""
    },
    // 219
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 220
    {
        0,
        "Hair",
        "#0",
        4,
        ""
    },
    // 221
    {
        0,
        "Subway",
        "#0",
        4,
        ""
    },
    // 222
    {
        0,
        "Age",
        "#0",
        6,
        ""
    },
    // 223
    {
        0,
        "...",
        "#0",
        3,
        ""
    },
    // 224
    {
        0,
        "My friend",
        "#0",
        6,
        ""
    },
    // 225
    {
        0,
        "That's not good",
        "#0",
        4,
        ""
    },
    // 226
    {
        0,
        "Friend",
        "#0",
        4,
        ""
    },
    // 227
    {
        0,
        "Well",
        "#0",
        3,
        ""
    },
    // 228
    {
        0,
        "Food",
        "#0",
        5,
        ""
    },
    // 229
    {
        0,
        "Carrots",
        "#0",
        3,
        ""
    },
    // 230
    {
        0,
        "School Lunch",
        "#0",
        4,
        ""
    },
    // 231
    {
        0,
        "Corn",
        "#0",
        4,
        ""
    },
    // 232
    {
        0,
        "Honestly",
        "#0",
        4,
        ""
    },
    // 233
    {
        0,
        "As a Friend",
        "#0",
        2,
        ""
    },
    // 234
    {
        0,
        "Honestly",
        "#0",
        4,
        ""
    },
    // 235
    {
        0,
        "Sorry",
        "#0",
        4,
        ""
    },
    // 236
    {
        0,
        "It's hard",
        "#0",
        4,
        ""
    },
    // 237
    {
        0,
        "I'm not good",
        "#0",
        3,
        ""
    },
    // 238
    {
        0,
        "Understand",
        "#0",
        6,
        ""
    },
    // 239
    {
        0,
        "But",
        "#0",
        3,
        ""
    },
    // 240
    {
        0,
        "Time Machine",
        "#0",
        6,
        ""
    },
    // 241
    {
        0,
        "Life...",
        "#0",
        3,
        ""
    },
    // 242
    {
        0,
        "Maybe",
        "#0",
        3,
        ""
    },
    // 243
    {
        0,
        "Impossible",
        "#0",
        4,
        ""
    },
    // 244
    {
        0,
        "Time Machine",
        "#0",
        7,
        ""
    },
    // 245
    {
        0,
        "If it exists",
        "#0",
        3,
        ""
    },
    // 246
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 247
    {
        0,
        "No",
        "#0",
        3,
        ""
    },
    // 248
    {
        0,
        "What kind?",
        "#0",
        4,
        ""
    },
    // 249
    {
        0,
        "Beard is Red?",
        "#0",
        3,
        ""
    },
    // 250
    {
        0,
        "Maybe I'll watch",
        "#0",
        6,
        ""
    },
    // 251
    {
        0,
        "Tell me little more",
        "#0",
        4,
        ""
    },
    // 252
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 253
    {
        0,
        "No",
        "#0",
        4,
        ""
    },
    // 254
    {
        0,
        "I see",
        "#0",
        3,
        ""
    },
    // 255
    {
        0,
        "Imagination",
        "#0",
        3,
        ""
    },
    // 256
    {
        0,
        "I get it",
        "#0",
        4,
        ""
    },
    // 257
    {
        0,
        "I heard",
        "#0",
        4,
        ""
    },
    // 258
    {
        0,
        "Beforehand",
        "#0",
        4,
        ""
    },
    // 259
    {
        0,
        ":-)",
        "#0",
        3,
        ""
    },
    // 260
    {
        0,
        "Good",
        "#0",
        4,
        ""
    },
    // 261
    {
        0,
        "Do you train?",
        "#0",
        4,
        ""
    },
    // 262
    {
        0,
        "Flexed Arm Hang",
        "#0",
        5,
        ""
    },
    // 263
    {
        0,
        "Yeah right",
        "#0",
        4,
        ""
    },
    // 264
    {
        0,
        "What is it?",
        "#0",
        3,
        ""
    },
    // 265
    {
        0,
        "?",
        "#0",
        6,
        ""
    },
    // 266
    {
        0,
        "Raining",
        "#0",
        4,
        ""
    },
    // 267
    {
        0,
        "Slept In",
        "#0",
        3,
        ""
    },
    // 268
    {
        0,
        "Don't worry",
        "#0",
        4,
        ""
    },
    // 269
    {
        0,
        "You ate it?",
        "#0",
        3,
        ""
    },
    // 270
    {
        0,
        "That's true",
        "#0",
        4,
        ""
    },
    // 271
    {
        0,
        "You're right",
        "#0",
        3,
        ""
    },
    // 272
    {
        0,
        "Jaded",
        "#0",
        3,
        ""
    },
    // 273
    {
        0,
        "I know.",
        "#0",
        4,
        ""
    },
    // 274
    {
        0,
        "Sorry",
        "#0",
        3,
        ""
    },
    // 275
    {
        0,
        "You!!!",
        "#0",
        3,
        ""
    },
    // 276
    {
        0,
        "B-day Money",
        "#0",
        4,
        ""
    },
    // 277
    {
        0,
        "Save Money",
        "#0",
        4,
        ""
    },
    // 278
    {
        0,
        "No Problem",
        "#0",
        4,
        ""
    },
    // 279
    {
        0,
        "Really?",
        "#0",
        3,
        ""
    },
    // 280
    {
        0,
        "Heh heh",
        "#0",
        3,
        ""
    },
    // 281
    {
        0,
        "Uh-huh",
        "#0",
        3,
        ""
    },
    // 282
    {
        0,
        "Yeah",
        "#0",
        3,
        ""
    },
    // 283
    {
        0,
        "That's true.",
        "#0",
        5,
        ""
    },
    // 284
    {
        0,
        "You're right",
        "#0",
        3,
        ""
    },
    // 285
    {
        0,
        "Yeah",
        "#0",
        4,
        ""
    },
    // 286
    {
        0,
        "Uh...",
        "#0",
        3,
        ""
    },
    // 287
    {
        0,
        "Sounds tasty",
        "#0",
        3,
        ""
    },
    // 288
    {
        0,
        "Picky about Rice",
        "#0",
        4,
        ""
    },
    // 289
    {
        0,
        "Not bit",
        "#0",
        4,
        ""
    },
    // 290
    {
        0,
        "Not Right",
        "#0",
        3,
        ""
    },
    // 291
    {
        0,
        "Is he?",
        "#0",
        3,
        ""
    },
    // 292
    {
        0,
        "Don't worry",
        "#0",
        5,
        ""
    },
    // 293
    {
        0,
        "...",
        "#0",
        3,
        ""
    },
};

ccMailData MailTbl[] =
{
    {
        0,
        0,
        0,
        "Power of the Bracelet",
        "Mia",
        1,
        11,
        "",
    },
    {
        1,
        0,
        0,
        "Keyword System",
        "CC Corporation",
        23,
        97,
        "",
    },
    {
        2,
        0,
        0,
        "Ple%%:*(",
        "Au]$",
        19,
        8,
        "",
    },
    {
        3,
        0,
        0,
        "Giant of Heavens",
        "ROY@BANDAI",
        24,
        19,
        "",
    },
    {
        4,
        0,
        0,
        "Registered yet?",
        "Yasuhiko",
        2,
        15,
        "",
    },
    {
        5,
        0,
        0,
        "Thank You",
        "CC Corporation",
        23,
        61,
        "",
    },
    {
        6,
        0,
        0,
        "Server Problems",
        "CC Corporation",
        23,
        11,
        "",
    },
    {
        7,
        0,
        0,
        "Ple[*(",
        "Au]$",
        19,
        6,
        "",
    },
    {
        8,
        1,
        0,
        "I believe you",
        "BlackRose",
        15,
        6,
        "",
        ReMail[0],
        ReMail[1],
    },
    {
        9,
        0,
        0,
        "Data Drain",
        "Helba",
        17,
        36,
        "",
    },
    {
        10,
        0,
        0,
        "Warning",
        "Anonymous",
        18,
        6,
        "",
    },
    {
        11,
        0,
        0,
        "You're Our Winner!",
        "CC Corporation",
        23,
        9,
        "",
    },
    {
        12,
        0,
        0,
        "Power of the Bracelet",
        "Mia",
        1,
        9,
        "",
    },
    {
        13,
        0,
        0,
        "I &a9^ t! >e (@rn",
        "Au]$",
        19,
        7,
        "",
    },
    {
        14,
        0,
        0,
        "Hey",
        "BlackRose",
        15,
        8,
        "",
    },
    {
        15,
        0,
        0,
        "WOW!",
        "BlackRose",
        15,
        21,
        "",
    },
    {
        16,
        1,
        0,
        "Hi hi!",
        "Mistral",
        16,
        5,
        "",
        ReMail[2],
        ReMail[3],
    },
    {
        17,
        1,
        0,
        "Hey",
        "BlackRose",
        15,
        2,
        "",
        ReMail[4],
        ReMail[5],
    },
    {
        18,
        0,
        0,
        "Did you read?",
        "BlackRose",
        15,
        3,
        "",
    },
    {
        19,
        0,
        0,
        "Found a clue!",
        "BlackRose",
        15,
        8,
        "",
    },
    {
        20,
        0,
        0,
        "Huh",
        "BlackRose",
        15,
        4,
        "",
    },
    {
        21,
        0,
        0,
        "Dear #0",
        "Helba",
        17,
        16,
        "",
    },
    {
        22,
        0,
        0,
        "(*ol$@y",
        "Au]$",
        19,
        8,
        "",
    },
    {
        23,
        0,
        0,
        "Cleared Game Data",
        "ROY@BANDAI",
        24,
        23,
        "",
    },
    {
        24,
        0,
        0,
        "Virus Cores 1",
        "Helba",
        17,
        46,
        "",
    },
    {
        25,
        1,
        0,
        "Is this for real?",
        "BlackRose",
        15,
        9,
        "",
        ReMail[6],
        ReMail[7],
    },
    {
        26,
        1,
        0,
        "Cooool :D",
        "Mistral",
        16,
        3,
        "",
        ReMail[8],
        ReMail[9],
    },
    {
        27,
        1,
        0,
        "No Subject",
        "Sanjuro",
        4,
        3,
        "",
        ReMail[10],
        ReMail[11],
    },
    {
        28,
        1,
        0,
        "Exhilarating!",
        "Piros",
        8,
        5,
        "",
        ReMail[12],
        ReMail[13],
    },
    {
        29,
        1,
        0,
        "Confirmation",
        "Gardenia",
        13,
        2,
        "",
        ReMail[14],
        ReMail[15],
    },
    {
        30,
        1,
        0,
        "I must get stronger!",
        "Natsume",
        11,
        5,
        "",
        ReMail[16],
        ReMail[17],
    },
    {
        31,
        0,
        0,
        "Fr%%1m*0t",
        "Au]$",
        19,
        9,
        "",
    },
    {
        32,
        0,
        0,
        "Information",
        "Anonymous",
        18,
        7,
        "",
    },
    {
        33,
        0,
        0,
        "Conclusion",
        "Lios",
        22,
        46,
        "",
    },
    {
        34,
        0,
        0,
        "Report",
        "Lios",
        22,
        3,
        "",
    },
    {
        35,
        0,
        0,
        "Investigate",
        "Lios",
        22,
        5,
        "",
    },
    {
        36,
        1,
        0,
        "Question",
        "BlackRose",
        15,
        4,
        "",
        ReMail[18],
        ReMail[19],
    },
    {
        37,
        0,
        0,
        "Enough",
        "BlackRose",
        15,
        9,
        "",
    },
    {
        38,
        0,
        0,
        "Ple^s6 C@me",
        "Au]$",
        19,
        7,
        "",
    },
    {
        39,
        0,
        0,
        "Board is Back",
        "BlackRose",
        15,
        3,
        "",
    },
    {
        40,
        0,
        0,
        "Reply from 01",
        "BlackRose",
        15,
        23,
        "",
    },
    {
        41,
        0,
        0,
        "Strange Room",
        "Linda",
        25,
        9,
        "",
    },
    {
        42,
        0,
        0,
        "Stand-By",
        "Lios",
        22,
        6,
        "",
    },
    {
        43,
        0,
        0,
        "Exchange",
        "Wiseman",
        9,
        7,
        "",
    },
    {
        44,
        0,
        0,
        "Epitaph of Twilight",
        "Wiseman",
        9,
        53,
        "",
    },
    {
        45,
        0,
        0,
        "What the?",
        "BlackRose",
        15,
        7,
        "",
    },
    {
        46,
        0,
        0,
        "Cleared Game Data",
        "RIKA@BANDAI",
        24,
        20,
        "",
    },
    {
        47,
        0,
        0,
        "Virus Cores 2",
        "Helba",
        17,
        32,
        "",
    },
    {
        48,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        4,
        "",
    },
    {
        49,
        0,
        0,
        "Notification",
        "CC Corporation",
        23,
        19,
        "",
    },
    {
        50,
        0,
        0,
        "Um...",
        "Mistral",
        16,
        4,
        "",
    },
    {
        51,
        0,
        0,
        "C'mon",
        "BlackRose",
        15,
        6,
        "",
    },
    {
        52,
        0,
        0,
        "\x83\xb0 Server Open",
        "CC Corporation",
        23,
        5,
        "",
    },
    {
        53,
        0,
        0,
        "No Subject",
        "BlackRose",
        15,
        4,
        "",
    },
    {
        54,
        1,
        0,
        "No Subject",
        "Wiseman",
        9,
        7,
        "",
        ReMail[20],
        ReMail[21],
    },
    {
        55,
        0,
        0,
        "Fool",
        "Piros",
        8,
        4,
        "",
    },
    {
        56,
        0,
        0,
        "Finally",
        "Gardenia",
        13,
        3,
        "",
    },
    {
        57,
        0,
        0,
        "No Subject",
        "Sanjuro",
        4,
        3,
        "",
    },
    {
        58,
        0,
        0,
        "Hello",
        "Natsume",
        11,
        4,
        "",
    },
    {
        59,
        0,
        0,
        "Wassup",
        "Rachel",
        12,
        3,
        "",
    },
    {
        60,
        0,
        0,
        "No Subject",
        "Moonstone",
        7,
        2,
        "",
    },
    {
        61,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        11,
        "",
    },
    {
        62,
        0,
        0,
        "Back",
        "Marlo",
        3,
        4,
        "",
    },
    {
        63,
        0,
        0,
        "Ha ha ha",
        "Nuke Usagimaru",
        5,
        3,
        "",
    },
    {
        64,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        13,
        "",
    },
    {
        65,
        0,
        0,
        "Plea%%9",
        "Au]$",
        19,
        5,
        "",
    },
    {
        66,
        0,
        0,
        "Orders",
        "Lios",
        22,
        3,
        "",
    },
    {
        67,
        0,
        0,
        "Perfect",
        "BlackRose",
        15,
        7,
        "",
    },
    {
        68,
        0,
        0,
        "No Subject",
        "Wiseman",
        9,
        17,
        "",
    },
    {
        69,
        0,
        0,
        "Operation",
        "Wiseman",
        9,
        10,
        "",
    },
    {
        70,
        0,
        0,
        "Operation 2",
        "Wiseman",
        9,
        27,
        "",
    },
    {
        71,
        0,
        0,
        "Cleared Game Data",
        "MIN@BANDAI",
        24,
        20,
        "",
    },
    {
        72,
        0,
        0,
        "Speak =@[&",
        "Au]$",
        19,
        3,
        "",
    },
    {
        73,
        0,
        0,
        "Virus Cores 3",
        "Helba",
        17,
        27,
        "",
    },
    {
        74,
        0,
        0,
        "Moving",
        "Lios",
        22,
        9,
        "",
    },
    {
        75,
        0,
        0,
        "Just a Little More",
        "Au]$",
        19,
        7,
        "",
    },
    {
        76,
        0,
        0,
        "Assemble",
        "Wiseman",
        9,
        4,
        "",
    },
    {
        77,
        0,
        0,
        "Board",
        "BlackRose",
        15,
        2,
        "",
    },
    {
        78,
        0,
        0,
        "I >m sorry",
        "Au]$",
        19,
        11,
        "",
    },
    {
        79,
        0,
        0,
        "Harald",
        "Tartarga",
        26,
        18,
        "",
    },
    {
        80,
        0,
        0,
        "System Normalized",
        "CC Corporation",
        23,
        7,
        "",
    },
    {
        81,
        0,
        0,
        "How Are You?",
        "Aura",
        20,
        5,
        "",
    },
    {
        82,
        0,
        0,
        "Virus Cores 4",
        "Helba",
        17,
        33,
        "",
    },
    {
        83,
        0,
        0,
        "No Subject",
        "Gardenia",
        13,
        3,
        "",
    },
    {
        84,
        0,
        0,
        "Giant of Heavens",
        "ROY@BANDAI",
        24,
        19,
        "",
    },
    {
        85,
        1,
        0,
        "What do you...",
        "BlackRose",
        15,
        6,
        "",
        ReMail[22],
        ReMail[23],
    },
    {
        86,
        1,
        0,
        "RE: Well sometimes...",
        "BlackRose",
        15,
        8,
        "",
        ReMail[24],
        ReMail[25],
    },
    {
        87,
        1,
        0,
        "RE: How about you?",
        "BlackRose",
        15,
        9,
        "",
        ReMail[26],
        ReMail[27],
    },
    {
        88,
        1,
        0,
        "RE: Sophomore...?!",
        "BlackRose",
        15,
        6,
        "",
        ReMail[28],
        ReMail[29],
    },
    {
        89,
        0,
        0,
        "RE: I'm in 8th grade",
        "BlackRose",
        15,
        8,
        "",
    },
    {
        90,
        1,
        0,
        "In the beginning",
        "BlackRose",
        15,
        3,
        "",
        ReMail[30],
        ReMail[31],
    },
    {
        91,
        0,
        0,
        "Stuff...",
        "BlackRose",
        15,
        4,
        "",
    },
    {
        92,
        1,
        0,
        "It's Mistral ;)",
        "Mistral",
        16,
        7,
        "",
        ReMail[32],
        ReMail[33],
    },
    {
        93,
        1,
        0,
        "RE: Apple Pie",
        "Mistral",
        16,
        10,
        "",
        ReMail[34],
        ReMail[35],
    },
    {
        94,
        1,
        0,
        "RE: Beef Stew",
        "Mistral",
        16,
        12,
        "",
        ReMail[36],
        ReMail[37],
    },
    {
        95,
        1,
        0,
        "RE: You're good cook",
        "Mistral",
        16,
        9,
        "",
        ReMail[38],
        ReMail[39],
    },
    {
        96,
        0,
        0,
        "RE: Sometimes...",
        "Mistral",
        16,
        13,
        "",
    },
    {
        97,
        0,
        0,
        "Do you",
        "Mistral",
        16,
        5,
        "",
    },
    {
        98,
        1,
        0,
        "Question",
        "Piros",
        8,
        7,
        "",
        ReMail[40],
        ReMail[41],
    },
    {
        99,
        1,
        0,
        "Ideas About Youth",
        "Piros",
        8,
        8,
        "",
        ReMail[42],
        ReMail[43],
    },
    {
        100,
        1,
        0,
        "RE: Good to Have",
        "Piros",
        8,
        16,
        "",
        ReMail[44],
        ReMail[45],
    },
    {
        101,
        0,
        0,
        "RE: Are you",
        "Piros",
        8,
        8,
        "",
    },
    {
        102,
        0,
        0,
        "Bit Worried",
        "Piros",
        8,
        5,
        "",
    },
    {
        103,
        1,
        0,
        "Yojimbo",
        "Sanjuro",
        4,
        6,
        "",
        ReMail[46],
        ReMail[47],
    },
    {
        104,
        1,
        0,
        "RE: Really?",
        "Sanjuro",
        4,
        11,
        "",
        ReMail[48],
        ReMail[49],
    },
    {
        105,
        1,
        0,
        "RE: Wow",
        "Sanjuro",
        4,
        10,
        "",
        ReMail[50],
        ReMail[51],
    },
    {
        106,
        0,
        0,
        "RE: That's",
        "Sanjuro",
        4,
        12,
        "",
    },
    {
        107,
        0,
        0,
        "Yojimbo",
        "Sanjuro",
        4,
        4,
        "",
    },
    {
        108,
        1,
        0,
        "Things I Like",
        "Gardenia",
        13,
        2,
        "",
        ReMail[52],
        ReMail[53],
    },
    {
        109,
        1,
        0,
        "RE: Really?",
        "Gardenia",
        13,
        5,
        "",
        ReMail[54],
        ReMail[55],
    },
    {
        110,
        1,
        0,
        "RE: I like them too",
        "Gardenia",
        13,
        7,
        "",
        ReMail[56],
        ReMail[57],
    },
    {
        111,
        0,
        0,
        "RE: Huh?",
        "Gardenia",
        13,
        11,
        "",
    },
    {
        112,
        0,
        0,
        "Hmmm",
        "Gardenia",
        13,
        4,
        "",
    },
    {
        113,
        1,
        0,
        "BIO",
        "Natsume",
        11,
        8,
        "",
        ReMail[58],
        ReMail[59],
    },
    {
        114,
        1,
        0,
        "RE: I'm 8th grade",
        "Natsume",
        11,
        15,
        "",
        ReMail[60],
        ReMail[61],
    },
    {
        115,
        1,
        0,
        "RE: I read",
        "Natsume",
        11,
        12,
        "",
        ReMail[62],
        ReMail[63],
    },
    {
        116,
        0,
        0,
        "RE: Favorite books",
        "Natsume",
        11,
        10,
        "",
    },
    {
        117,
        0,
        0,
        "=)",
        "Natsume",
        11,
        6,
        "",
    },
    {
        118,
        0,
        0,
        "Revenge!",
        "Piros",
        8,
        6,
        "",
    },
    {
        119,
        0,
        0,
        "No Subject",
        "Gardenia",
        13,
        3,
        "",
    },
    {
        120,
        0,
        0,
        "Help Needed",
        "Sanjuro",
        4,
        6,
        "",
    },
    {
        121,
        0,
        0,
        "I'll be stronger!",
        "Natsume",
        11,
        6,
        "",
    },
    {
        122,
        0,
        0,
        "Don't have to",
        "Moonstone",
        7,
        3,
        "",
    },
    {
        123,
        0,
        0,
        "Reversed City",
        "RIKA@BANDAI",
        24,
        10,
        "",
    },
    {
        124,
        1,
        0,
        "Yesterday",
        "BlackRose",
        15,
        5,
        "",
        ReMail[64],
        ReMail[65],
    },
    {
        125,
        1,
        0,
        "RE: I heard",
        "BlackRose",
        15,
        7,
        "",
        ReMail[66],
        ReMail[67],
    },
    {
        126,
        1,
        0,
        "RE: Swim?",
        "BlackRose",
        15,
        8,
        "",
        ReMail[68],
        ReMail[69],
    },
    {
        127,
        1,
        0,
        "RE: Everyday...",
        "BlackRose",
        15,
        10,
        "",
        ReMail[70],
        ReMail[71],
    },
    {
        128,
        0,
        0,
        "RE: Resistance",
        "BlackRose",
        15,
        10,
        "",
    },
    {
        129,
        0,
        0,
        "Recently",
        "BlackRose",
        15,
        7,
        "",
    },
    {
        130,
        1,
        0,
        "Choclate",
        "Mistral",
        16,
        7,
        "",
        ReMail[72],
        ReMail[73],
    },
    {
        131,
        1,
        0,
        "RE: I hate it!",
        "Mistral",
        16,
        6,
        "",
        ReMail[74],
        ReMail[75],
    },
    {
        132,
        1,
        0,
        "RE: Yeah",
        "Mistral",
        16,
        9,
        "",
        ReMail[76],
        ReMail[77],
    },
    {
        133,
        1,
        0,
        "RE: Really?",
        "Mistral",
        16,
        9,
        "",
        ReMail[78],
        ReMail[79],
    },
    {
        134,
        0,
        0,
        "RE: New Flavors",
        "Mistral",
        16,
        15,
        "",
    },
    {
        135,
        0,
        0,
        "You in Love?",
        "Mistral",
        16,
        6,
        "",
    },
    {
        136,
        1,
        0,
        "Question 2",
        "Piros",
        8,
        7,
        "",
        ReMail[80],
        ReMail[81],
    },
    {
        137,
        1,
        0,
        "Answer to Love",
        "Piros",
        8,
        8,
        "",
        ReMail[82],
        ReMail[83],
    },
    {
        138,
        1,
        0,
        "Answer to Yakitori",
        "Piros",
        8,
        6,
        "",
        ReMail[84],
        ReMail[85],
    },
    {
        139,
        0,
        0,
        "Answer to Ramen",
        "Piros",
        8,
        5,
        "",
    },
    {
        140,
        0,
        0,
        "Team",
        "Piros",
        8,
        5,
        "",
    },
    {
        141,
        1,
        0,
        "Hidden Fortress",
        "Sanjuro",
        4,
        5,
        "",
        ReMail[86],
        ReMail[87],
    },
    {
        142,
        1,
        0,
        "Hidden Fortress 2",
        "Sanjuro",
        4,
        5,
        "",
        ReMail[88],
        ReMail[89],
    },
    {
        143,
        1,
        0,
        "RE: !!",
        "Sanjuro",
        4,
        10,
        "",
        ReMail[90],
        ReMail[91],
    },
    {
        144,
        0,
        0,
        "RE: I'll watch it!",
        "Sanjuro",
        4,
        10,
        "",
    },
    {
        145,
        0,
        0,
        "Sorry",
        "Sanjuro",
        4,
        5,
        "",
    },
    {
        146,
        1,
        0,
        "Movies",
        "Gardenia",
        13,
        3,
        "",
        ReMail[92],
        ReMail[93],
    },
    {
        147,
        1,
        0,
        "RE: Foreign Films",
        "Gardenia",
        13,
        6,
        "",
        ReMail[94],
        ReMail[95],
    },
    {
        148,
        1,
        0,
        "RE: Recent ones?",
        "Gardenia",
        13,
        7,
        "",
        ReMail[96],
        ReMail[97],
    },
    {
        149,
        0,
        0,
        "RE: What was it?",
        "Gardenia",
        13,
        10,
        "",
    },
    {
        150,
        0,
        0,
        "Hmm...uh",
        "Gardenia",
        13,
        5,
        "",
    },
    {
        151,
        1,
        0,
        "Lord of the Rings",
        "Natsume",
        11,
        4,
        "",
        ReMail[98],
        ReMail[99],
    },
    {
        152,
        1,
        0,
        "RE: What is it about?",
        "Natsume",
        11,
        10,
        "",
        ReMail[100],
        ReMail[101],
    },
    {
        153,
        1,
        0,
        "RE: Fantasy Novels",
        "Natsume",
        11,
        15,
        "",
        ReMail[102],
        ReMail[103],
    },
    {
        154,
        0,
        0,
        "RE: Three Books!",
        "Natsume",
        11,
        14,
        "",
    },
    {
        155,
        0,
        0,
        "A Question",
        "Natsume",
        11,
        6,
        "",
    },
    {
        156,
        1,
        0,
        "Hobbies...",
        "Moonstone",
        7,
        2,
        "",
        ReMail[104],
        ReMail[105],
    },
    {
        157,
        1,
        0,
        "RE: My hobbies?",
        "Moonstone",
        7,
        10,
        "",
        ReMail[106],
        ReMail[107],
    },
    {
        158,
        1,
        0,
        "RE: Jogging",
        "Moonstone",
        7,
        11,
        "",
        ReMail[108],
        ReMail[109],
    },
    {
        159,
        0,
        0,
        "RE: Wow",
        "Moonstone",
        7,
        12,
        "",
    },
    {
        160,
        0,
        0,
        "No Subject",
        "Moonstone",
        7,
        3,
        "",
    },
    {
        161,
        1,
        0,
        "Introduction",
        "Marlo",
        3,
        7,
        "",
        ReMail[110],
        ReMail[111],
    },
    {
        162,
        1,
        0,
        "RE: Me Too",
        "Marlo",
        3,
        9,
        "",
        ReMail[112],
        ReMail[113],
    },
    {
        163,
        1,
        0,
        "RE: Marlo's Character",
        "Marlo",
        3,
        10,
        "",
        ReMail[114],
        ReMail[115],
    },
    {
        164,
        0,
        0,
        "RE: Actually",
        "Marlo",
        3,
        11,
        "",
    },
    {
        165,
        0,
        0,
        "Hey",
        "Marlo",
        3,
        7,
        "",
    },
    {
        166,
        1,
        0,
        "Wassup!",
        "Rachel",
        12,
        7,
        "",
        ReMail[116],
        ReMail[117],
    },
    {
        167,
        1,
        0,
        "RE: Editor of?",
        "Rachel",
        12,
        18,
        "",
        ReMail[118],
        ReMail[119],
    },
    {
        168,
        1,
        0,
        "RE: Why",
        "Rachel",
        12,
        14,
        "",
        ReMail[120],
        ReMail[121],
    },
    {
        169,
        0,
        0,
        "RE: Too bad",
        "Rachel",
        12,
        11,
        "",
    },
    {
        170,
        0,
        0,
        "No Subject",
        "Rachel",
        12,
        5,
        "",
    },
    {
        171,
        1,
        0,
        "About Me",
        "Nuke Usagimaru",
        5,
        4,
        "",
        ReMail[122],
        ReMail[123],
    },
    {
        172,
        1,
        0,
        "RE: Hey",
        "Nuke Usagimaru",
        5,
        7,
        "",
        ReMail[124],
        ReMail[125],
    },
    {
        173,
        1,
        0,
        "RE: ...hey",
        "Nuke Usagimaru",
        5,
        7,
        "",
        ReMail[126],
        ReMail[127],
    },
    {
        174,
        0,
        0,
        "RE: Huh?",
        "Nuke Usagimaru",
        5,
        7,
        "",
    },
    {
        175,
        0,
        0,
        "Having Fun?",
        "Nuke Usagimaru",
        5,
        5,
        "",
    },
    {
        176,
        0,
        0,
        "Yo!",
        "Nuke Usagimaru",
        5,
        19,
        "",
    },
    {
        177,
        0,
        0,
        "Necrotic Eye",
        "Marlo",
        3,
        5,
        "",
    },
    {
        178,
        0,
        0,
        "Jobs",
        "Rachel",
        12,
        15,
        "",
    },
    {
        179,
        0,
        0,
        "No Subject",
        "Gardenia",
        13,
        2,
        "",
    },
    {
        180,
        0,
        0,
        "I give up",
        "Sanjuro",
        4,
        21,
        "",
    },
    {
        181,
        0,
        0,
        "Treasure",
        "Moonstone",
        7,
        3,
        "",
    },
    {
        182,
        0,
        0,
        "Giant Creature",
        "MIN@BANDAI",
        24,
        7,
        "",
    },
    {
        183,
        1,
        0,
        "Recently",
        "BlackRose",
        15,
        4,
        "",
        ReMail[128],
        ReMail[129],
    },
    {
        184,
        1,
        0,
        "RE: Really?",
        "BlackRose",
        15,
        7,
        "",
        ReMail[130],
        ReMail[131],
    },
    {
        185,
        1,
        0,
        "RE: Unusual Weather",
        "BlackRose",
        15,
        6,
        "",
        ReMail[132],
        ReMail[133],
    },
    {
        186,
        1,
        0,
        "RE: Like Swarms?",
        "BlackRose",
        15,
        9,
        "",
        ReMail[134],
        ReMail[135],
    },
    {
        187,
        0,
        0,
        "RE: Adventure Movies",
        "BlackRose",
        15,
        13,
        "",
    },
    {
        188,
        1,
        0,
        "At school",
        "BlackRose",
        15,
        11,
        "",
        ReMail[136],
        ReMail[137],
    },
    {
        189,
        0,
        0,
        "FYI",
        "BlackRose",
        15,
        10,
        "",
    },
    {
        190,
        1,
        0,
        "Card Games",
        "Wiseman",
        9,
        6,
        "",
        ReMail[138],
        ReMail[139],
    },
    {
        191,
        1,
        0,
        "RE: No",
        "Wiseman",
        9,
        6,
        "",
        ReMail[140],
        ReMail[141],
    },
    {
        192,
        1,
        0,
        "RE: What is it like?",
        "Wiseman",
        9,
        11,
        "",
        ReMail[142],
        ReMail[143],
    },
    {
        193,
        1,
        0,
        "RE: Sounds interesting",
        "Wiseman",
        9,
        10,
        "",
        ReMail[144],
        ReMail[145],
    },
    {
        194,
        0,
        0,
        "RE: Digimon Cards...",
        "Wiseman",
        9,
        9,
        "",
    },
    {
        195,
        0,
        0,
        "Trading",
        "Wiseman",
        9,
        8,
        "",
    },
    {
        196,
        1,
        0,
        "The World",
        "Balmung",
        6,
        8,
        "",
        ReMail[146],
        ReMail[147],
    },
    {
        197,
        1,
        0,
        "RE: Hmmm",
        "Balmung",
        6,
        6,
        "",
        ReMail[148],
        ReMail[149],
    },
    {
        198,
        1,
        0,
        "RE: Yeah it might be",
        "Balmung",
        6,
        9,
        "",
        ReMail[150],
        ReMail[151],
    },
    {
        199,
        1,
        0,
        "RE: That's not true",
        "Balmung",
        6,
        12,
        "",
        ReMail[152],
        ReMail[153],
    },
    {
        200,
        0,
        0,
        "RE: I don't know",
        "Balmung",
        6,
        8,
        "",
    },
    {
        201,
        0,
        0,
        "Actually",
        "Balmung",
        6,
        5,
        "",
    },
    {
        202,
        1,
        0,
        "Fair eyes",
        "Piros",
        8,
        7,
        "",
        ReMail[154],
        ReMail[155],
    },
    {
        203,
        1,
        0,
        "RE: Friendship",
        "Piros",
        8,
        10,
        "",
        ReMail[156],
        ReMail[157],
    },
    {
        204,
        1,
        0,
        "RE: No... ",
        "Piros",
        8,
        9,
        "",
        ReMail[158],
        ReMail[159],
    },
    {
        205,
        0,
        0,
        "RE: Friendship",
        "Piros",
        8,
        15,
        "",
    },
    {
        206,
        0,
        0,
        "Twilight Messengers",
        "Piros",
        8,
        6,
        "",
    },
    {
        207,
        1,
        0,
        "Musashi",
        "Sanjuro",
        4,
        3,
        "",
        ReMail[160],
        ReMail[161],
    },
    {
        208,
        1,
        0,
        "Musashi 2",
        "Sanjuro",
        4,
        5,
        "",
        ReMail[162],
        ReMail[163],
    },
    {
        209,
        1,
        0,
        "RE: Yeah",
        "Sanjuro",
        4,
        9,
        "",
        ReMail[164],
        ReMail[165],
    },
    {
        210,
        0,
        0,
        "RE: Ambidextrous",
        "Sanjuro",
        4,
        12,
        "",
    },
    {
        211,
        0,
        0,
        "An American",
        "Sanjuro",
        4,
        14,
        "",
    },
    {
        212,
        1,
        0,
        "Cats",
        "Gardenia",
        13,
        3,
        "",
        ReMail[166],
        ReMail[167],
    },
    {
        213,
        1,
        0,
        "RE: Cute",
        "Gardenia",
        13,
        6,
        "",
        ReMail[168],
        ReMail[169],
    },
    {
        214,
        1,
        0,
        "RE: What about them?",
        "Gardenia",
        13,
        6,
        "",
        ReMail[170],
        ReMail[171],
    },
    {
        215,
        0,
        0,
        "RE: Don't kiss up?",
        "Gardenia",
        13,
        9,
        "",
    },
    {
        216,
        0,
        0,
        "Be strong",
        "Gardenia",
        13,
        4,
        "",
    },
    {
        217,
        1,
        0,
        "Dinner!",
        "Natsume",
        11,
        6,
        "",
        ReMail[172],
        ReMail[173],
    },
    {
        218,
        1,
        0,
        "RE: Food",
        "Natsume",
        11,
        11,
        "",
        ReMail[174],
        ReMail[175],
    },
    {
        219,
        1,
        0,
        "RE: Good enough!",
        "Natsume",
        11,
        10,
        "",
        ReMail[176],
        ReMail[177],
    },
    {
        220,
        0,
        0,
        "RE: Beef Stew",
        "Natsume",
        11,
        9,
        "",
    },
    {
        221,
        0,
        0,
        "Um... ",
        "Natsume",
        11,
        8,
        "",
    },
    {
        222,
        1,
        0,
        "Pup",
        "Moonstone",
        7,
        2,
        "",
        ReMail[178],
        ReMail[179],
    },
    {
        223,
        1,
        0,
        "RE: Dog?",
        "Moonstone",
        7,
        12,
        "",
        ReMail[180],
        ReMail[181],
    },
    {
        224,
        1,
        0,
        "RE: Puppies",
        "Moonstone",
        7,
        10,
        "",
        ReMail[182],
        ReMail[183],
    },
    {
        225,
        0,
        0,
        "RE: 30 minutes!!",
        "Moonstone",
        7,
        9,
        "",
    },
    {
        226,
        0,
        0,
        "No subject",
        "Moonstone",
        7,
        3,
        "",
    },
    {
        227,
        1,
        0,
        "My life",
        "Marlo",
        3,
        7,
        "",
        ReMail[184],
        ReMail[185],
    },
    {
        228,
        1,
        0,
        "RE: Coolness",
        "Marlo",
        3,
        9,
        "",
        ReMail[186],
        ReMail[187],
    },
    {
        229,
        1,
        0,
        "RE: Sounds Like",
        "Marlo",
        3,
        11,
        "",
        ReMail[188],
        ReMail[189],
    },
    {
        230,
        0,
        0,
        "RE: Wannabe",
        "Marlo",
        3,
        17,
        "",
    },
    {
        231,
        0,
        0,
        "Weirdo",
        "Marlo",
        3,
        10,
        "",
    },
    {
        232,
        1,
        0,
        "Highschool",
        "Rachel",
        12,
        9,
        "",
        ReMail[190],
        ReMail[191],
    },
    {
        233,
        1,
        0,
        "RE: Badminton?",
        "Rachel",
        12,
        12,
        "",
        ReMail[192],
        ReMail[193],
    },
    {
        234,
        1,
        0,
        "RE: Too dry",
        "Rachel",
        12,
        18,
        "",
        ReMail[194],
        ReMail[195],
    },
    {
        235,
        0,
        0,
        "RE: Art class",
        "Rachel",
        12,
        19,
        "",
    },
    {
        236,
        0,
        0,
        "Rules",
        "Rachel",
        12,
        7,
        "",
    },
    {
        237,
        1,
        0,
        "Books",
        "Nuke Usagimaru",
        5,
        5,
        "",
        ReMail[196],
        ReMail[197],
    },
    {
        238,
        1,
        0,
        "RE: I see",
        "Nuke Usagimaru",
        5,
        6,
        "",
        ReMail[198],
        ReMail[199],
    },
    {
        239,
        1,
        0,
        "RE: I see",
        "Nuke Usagimaru",
        5,
        5,
        "",
        ReMail[200],
        ReMail[201],
    },
    {
        240,
        0,
        0,
        "RE: Man!",
        "Nuke Usagimaru",
        5,
        6,
        "",
    },
    {
        241,
        0,
        0,
        "Talent",
        "Nuke Usagimaru",
        5,
        6,
        "",
    },
    {
        242,
        1,
        0,
        "Greetings",
        "Terajima Ryoko",
        14,
        9,
        "",
        ReMail[202],
        ReMail[203],
    },
    {
        243,
        1,
        0,
        "Not at all",
        "Terajima Ryoko",
        14,
        12,
        "",
        ReMail[204],
        ReMail[205],
    },
    {
        244,
        1,
        0,
        "RE: I see",
        "Terajima Ryoko",
        14,
        12,
        "",
        ReMail[206],
        ReMail[207],
    },
    {
        245,
        0,
        0,
        "RE: Field Trip",
        "Terajima Ryoko",
        14,
        13,
        "",
    },
    {
        246,
        0,
        0,
        "Friends",
        "Terajima Ryoko",
        14,
        5,
        "",
    },
    {
        247,
        0,
        0,
        "Got time?",
        "Marlo",
        3,
        4,
        "",
    },
    {
        248,
        0,
        0,
        "Rescue Service",
        "Rachel",
        12,
        23,
        "",
    },
    {
        249,
        1,
        0,
        "A thought",
        "BlackRose",
        15,
        7,
        "",
        ReMail[208],
        ReMail[209],
    },
    {
        250,
        1,
        0,
        "Newbies",
        "BlackRose",
        15,
        8,
        "",
        ReMail[210],
        ReMail[211],
    },
    {
        251,
        1,
        0,
        "RE: But",
        "BlackRose",
        15,
        9,
        "",
        ReMail[212],
        ReMail[213],
    },
    {
        252,
        0,
        0,
        "RE: The Incident",
        "BlackRose",
        15,
        13,
        "",
    },
    {
        253,
        0,
        0,
        "Corrupt Player",
        "Piros",
        8,
        22,
        "",
    },
    {
        254,
        1,
        0,
        "You know",
        "BlackRose",
        15,
        8,
        "",
        ReMail[214],
        ReMail[215],
    },
    {
        255,
        0,
        0,
        "Wrap!",
        "BlackRose",
        15,
        13,
        "",
    },
    {
        256,
        1,
        0,
        "Work at home",
        "Mistral",
        16,
        5,
        "",
        ReMail[216],
        ReMail[217],
    },
    {
        257,
        1,
        0,
        "RE: Well",
        "Mistral",
        16,
        6,
        "",
        ReMail[218],
        ReMail[219],
    },
    {
        258,
        1,
        0,
        "RE: Pretend",
        "Mistral",
        16,
        9,
        "",
        ReMail[220],
        ReMail[221],
    },
    {
        259,
        1,
        0,
        "RE: Hair",
        "Mistral",
        16,
        9,
        "",
        ReMail[222],
        ReMail[223],
    },
    {
        260,
        0,
        0,
        "RE: Age",
        "Mistral",
        16,
        12,
        "",
    },
    {
        261,
        0,
        0,
        "In a bit",
        "Mistral",
        16,
        5,
        "",
    },
    {
        262,
        0,
        0,
        "Found",
        "Moonstone",
        7,
        7,
        "",
    },
    {
        263,
        1,
        0,
        "Lima Beans",
        "Wiseman",
        9,
        6,
        "",
        ReMail[224],
        ReMail[225],
    },
    {
        264,
        1,
        0,
        "RE: That's not good",
        "Wiseman",
        9,
        8,
        "",
        ReMail[226],
        ReMail[227],
    },
    {
        265,
        1,
        0,
        "RE: Friend",
        "Wiseman",
        9,
        9,
        "",
        ReMail[228],
        ReMail[229],
    },
    {
        266,
        1,
        0,
        "RE: Food",
        "Wiseman",
        9,
        12,
        "",
        ReMail[230],
        ReMail[231],
    },
    {
        267,
        0,
        0,
        "RE: Corn",
        "Wiseman",
        9,
        10,
        "",
    },
    {
        268,
        0,
        0,
        "Come support me!",
        "Wiseman",
        9,
        8,
        "",
    },
    {
        269,
        1,
        0,
        "Question",
        "Balmung",
        6,
        6,
        "",
        ReMail[232],
        ReMail[233],
    },
    {
        270,
        1,
        0,
        "RE: As a Friend",
        "Balmung",
        6,
        8,
        "",
        ReMail[234],
        ReMail[235],
    },
    {
        271,
        1,
        0,
        "RE: Honestly",
        "Balmung",
        6,
        8,
        "",
        ReMail[236],
        ReMail[237],
    },
    {
        272,
        1,
        0,
        "RE: It's hard",
        "Balmung",
        6,
        10,
        "",
        ReMail[238],
        ReMail[239],
    },
    {
        273,
        0,
        0,
        "RE: Understand",
        "Balmung",
        6,
        10,
        "",
    },
    {
        274,
        0,
        0,
        "Join me?",
        "Balmung",
        6,
        6,
        "",
    },
    {
        275,
        1,
        0,
        "Fair eyes",
        "Piros",
        8,
        6,
        "",
        ReMail[240],
        ReMail[241],
    },
    {
        276,
        1,
        0,
        "RE: Time Machine",
        "Piros",
        8,
        16,
        "",
        ReMail[242],
        ReMail[243],
    },
    {
        277,
        1,
        0,
        "RE: Maybe",
        "Piros",
        8,
        11,
        "",
        ReMail[244],
        ReMail[245],
    },
    {
        278,
        0,
        0,
        "Curious...",
        "Piros",
        8,
        11,
        "",
    },
    {
        279,
        0,
        0,
        "Um...",
        "Piros",
        8,
        4,
        "",
    },
    {
        280,
        1,
        0,
        "Red Beard",
        "Sanjuro",
        4,
        4,
        "",
        ReMail[246],
        ReMail[247],
    },
    {
        281,
        1,
        0,
        "RE: Yeah",
        "Sanjuro",
        4,
        13,
        "",
        ReMail[248],
        ReMail[249],
    },
    {
        282,
        1,
        0,
        "RE: What kind?",
        "Sanjuro",
        4,
        13,
        "",
        ReMail[250],
        ReMail[251],
    },
    {
        283,
        0,
        0,
        "Red beard 2",
        "Sanjuro",
        4,
        6,
        "",
    },
    {
        284,
        0,
        0,
        "To meet or not",
        "Sanjuro",
        4,
        12,
        "",
    },
    {
        285,
        1,
        0,
        "No subject",
        "Gardenia",
        13,
        3,
        "",
        ReMail[252],
        ReMail[253],
    },
    {
        286,
        1,
        0,
        "RE: Yeah",
        "Gardenia",
        13,
        12,
        "",
        ReMail[254],
        ReMail[255],
    },
    {
        287,
        1,
        0,
        "RE: I see",
        "Gardenia",
        13,
        9,
        "",
        ReMail[256],
        ReMail[257],
    },
    {
        288,
        0,
        0,
        "RE: I get it",
        "Gardenia",
        13,
        12,
        "",
    },
    {
        289,
        0,
        0,
        "No subject",
        "Gardenia",
        13,
        3,
        "",
    },
    {
        290,
        1,
        0,
        "Flexed Arm Hang",
        "Natsume",
        11,
        6,
        "",
        ReMail[258],
        ReMail[259],
    },
    {
        291,
        1,
        0,
        "RE: Beforehand",
        "Natsume",
        11,
        14,
        "",
        ReMail[260],
        ReMail[261],
    },
    {
        292,
        1,
        0,
        "RE: Good",
        "Natsume",
        11,
        6,
        "",
        ReMail[262],
        ReMail[263],
    },
    {
        293,
        0,
        0,
        "RE: Flexed Arm Hang",
        "Natsume",
        11,
        12,
        "",
    },
    {
        294,
        0,
        0,
        "Mission accomplished!",
        "Natsume",
        11,
        10,
        "",
    },
    {
        295,
        1,
        0,
        "The pup",
        "Moonstone",
        7,
        2,
        "",
        ReMail[264],
        ReMail[265],
    },
    {
        296,
        1,
        0,
        "RE: What is it?",
        "Moonstone",
        7,
        9,
        "",
        ReMail[266],
        ReMail[267],
    },
    {
        297,
        1,
        0,
        "RE: Raining",
        "Moonstone",
        7,
        9,
        "",
        ReMail[268],
        ReMail[269],
    },
    {
        298,
        0,
        0,
        "RE: Don't worry",
        "Moonstone",
        7,
        7,
        "",
    },
    {
        299,
        0,
        0,
        "Relief",
        "Moonstone",
        7,
        8,
        "",
    },
    {
        300,
        1,
        0,
        "Weirdness",
        "Marlo",
        3,
        5,
        "",
        ReMail[270],
        ReMail[271],
    },
    {
        301,
        1,
        0,
        "RE: That's true",
        "Marlo",
        3,
        9,
        "",
        ReMail[272],
        ReMail[273],
    },
    {
        302,
        1,
        0,
        "RE: I know.",
        "Marlo",
        3,
        11,
        "",
        ReMail[274],
        ReMail[275],
    },
    {
        303,
        0,
        0,
        "RE: Sorry",
        "Marlo",
        3,
        15,
        "",
    },
    {
        304,
        0,
        0,
        "Hey",
        "Marlo",
        3,
        9,
        "",
    },
    {
        305,
        1,
        0,
        "Savings",
        "Rachel",
        12,
        13,
        "",
        ReMail[276],
        ReMail[277],
    },
    {
        306,
        1,
        0,
        "RE:B-day Money,",
        "Rachel",
        12,
        9,
        "",
        ReMail[278],
        ReMail[279],
    },
    {
        307,
        1,
        0,
        "RE: No Problem",
        "Rachel",
        12,
        27,
        "",
        ReMail[280],
        ReMail[281],
    },
    {
        308,
        0,
        0,
        "RE: Heh heh",
        "Rachel",
        12,
        20,
        "",
    },
    {
        309,
        0,
        0,
        "Next time",
        "Rachel",
        12,
        6,
        "",
    },
    {
        310,
        1,
        0,
        "Canned Foods",
        "Nuke Usagimaru",
        5,
        4,
        "",
        ReMail[282],
        ReMail[283],
    },
    {
        311,
        1,
        0,
        "RE: Yeah",
        "Nuke Usagimaru",
        5,
        9,
        "",
        ReMail[284],
        ReMail[285],
    },
    {
        312,
        1,
        0,
        "RE: You're right",
        "Nuke Usagimaru",
        5,
        12,
        "",
        ReMail[286],
        ReMail[287],
    },
    {
        313,
        0,
        0,
        "RE: Uh...",
        "Nuke Usagimaru",
        5,
        13,
        "",
    },
    {
        314,
        0,
        0,
        "Drop by",
        "Nuke Usagimaru",
        5,
        6,
        "",
    },
    {
        315,
        1,
        0,
        "I'm sure you know",
        "Terajima Ryoko",
        14,
        16,
        "",
        ReMail[288],
        ReMail[289],
    },
    {
        316,
        1,
        0,
        "RE: Not bit",
        "Terajima Ryoko",
        14,
        17,
        "",
        ReMail[290],
        ReMail[291],
    },
    {
        317,
        1,
        0,
        "RE: Funny?",
        "Terajima Ryoko",
        14,
        10,
        "",
        ReMail[292],
        ReMail[293],
    },
    {
        318,
        0,
        0,
        "RE: Don't worry",
        "Terajima Ryoko",
        14,
        13,
        "",
    },
    {
        319,
        0,
        0,
        "#0!",
        "Terajima Ryoko",
        14,
        12,
        "",
    },
    {
        320,
        0,
        0,
        "Version Update",
        "CC Corporation",
        23,
        27,
        "",
    },
    {
        321,
        0,
        0,
        "Tetrapod",
        "BlackRose",
        15,
        4,
        "",
    },
    {
        322,
        0,
        0,
        "Have a favor",
        "Terajima Ryoko",
        14,
        10,
        "",
    },
    {
        323,
        0,
        0,
        "Please Help",
        "Terajima Ryoko",
        14,
        9,
        "",
    },
    {
        324,
        0,
        0,
        "I'm off",
        "BlackRose",
        15,
        8,
        "",
    },
    {
        325,
        0,
        0,
        "Rebirth",
        "Aura",
        20,
        17,
        "",
    },
};
