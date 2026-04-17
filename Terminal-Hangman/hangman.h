enum AttemptState
{
    HANGED,
    HALF_HANGED,
    CHILLING
};

void clearBuffer(void);
void checkAttempts(int attempts);
void showHangmanText(void);
