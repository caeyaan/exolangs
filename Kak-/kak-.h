#ifndef KAK_
#define KAK_

extern int pointer;
extern unsigned _BitInt(8) tape[256]; // TODO: replace with unsigned char or something
extern char source[4096];

void InitTape(void);
void ImportSource(const char* path);

#endif
