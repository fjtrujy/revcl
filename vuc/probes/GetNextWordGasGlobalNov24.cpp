// Original-length partial scanner reconstructed with the real global counter.
// Both configured GCC snapshots reproduce 133/135 instruction bytes.
extern int currentPosition;
extern int wordPosition;
extern char word[1024];

const char *GetNextWord(const char *input)
{
    for (;;) {
        char c = *input;
        if (c <= 10) {
            if (c < 9)
                goto start;
        } else if (c != ' ') {
            goto start;
        }
        ++currentPosition;
        ++input;
    }
start:
    wordPosition = currentPosition;
    char *dest = word;
    for (;;) {
        char c = *input;
        switch (c) {
        case 0: case 9: case 32: case 44: case 46: case 91:
            goto done;
        default:
            break;
        }
        *dest = c;
        ++currentPosition;
        ++input;
        ++dest;
    }
done:
    *dest = 0;
    return input;
}
