/*
 *
 * Source: main.cpp
 * @author: amaru
 *
 * */

/*** includes ***/
#include <cctype>
#include <cstdio>
#include <cstdlib> // atexit()
#include <cerrno>
#include <termios.h>
#include <unistd.h> // read keypresses

/*** data ***/
struct termios orig_termios; // store original attributes in global orig_termiso for full accessibility

/*
 * Die: print error msg and exit
 */
void die(const char *s) {
    perror(s);
    exit(1);
}

/*
 * Disable Raw mode
 */

void disableRawMode() {
    if(tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios) == -1) die("tcsetattr");
}

/*
 * Enable Raw mode
 */

void enableRawMode() {
    
    if (tcgetattr(STDIN_FILENO, &orig_termios) == -1) die("tcgetattr"); // gets original attributes
    atexit(disableRawMode); // register disableRawMode once exit by main() --> later implement exit()
    
    struct termios raw = orig_termios;                          // assign orig_termios to raw (make copy)
    raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);            // disable ECHO
                                                                // disable Canonical Mode --> Turn on Raw mode
                                                                // disable sigint and sigtstp for suspensions
                                                                // disable implenetation defined input processing
    raw.c_iflag &= ~(BRKINT | INPCK | ISTRIP | ICRNL | IXON);   // disable software flow control
                                                                // stop terminal translations in carriage returns
    raw.c_oflag &= ~(OPOST); // turn off automatic output processing
    raw.c_cflag |= (CS8); // set char size to 8 bits per byte

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) die("tcsetattr"); // discard any attributes in input buffer then apply orig_termios

}

/*** init ***/
int main(int argc, char** argv) {
    enableRawMode(); // enable raw mode
    
    char c;
    while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q') {
        if (iscntrl(c)) {
            printf("%d\n", c);
        } else {
            printf("%d ('%c')\n", c, c);
        }
    }

    return 0;

}
