```c++
void DG_ReadInput(void)
{
	static char prev_input_buffer[INPUT_BUFFER_LEN];
	static char raw_input_buffer[INPUT_BUFFER_LEN];

	memcpy(prev_input_buffer, input_buffer, INPUT_BUFFER_LEN);
	memset(raw_input_buffer, '\0', INPUT_BUFFER_LEN);
	memset(input_buffer, '\0', INPUT_BUFFER_LEN);
	memset(event_buffer, '\0', 2u * EVENT_BUFFER_LEN);
	event_buf_loc = event_buffer;
#if defined(__unix__) || defined(__unix) || (defined(__APPLE__) && defined(__MACH__))
	struct termios oldt, newt;

	/* Disable canonical mode */
	CALL(tcgetattr(STDIN_FILENO, &oldt), "DG_DrawFrame: tcgetattr error %d");
	newt = oldt;
	newt.c_lflag &= ~(ICANON);
	newt.c_cc[VMIN] = 0;
	newt.c_cc[VTIME] = 0;
	CALL(tcsetattr(STDIN_FILENO, TCSANOW, &newt), "DG_DrawFrame: tcsetattr error %d");

	CALL(read(2, raw_input_buffer, INPUT_BUFFER_LEN - 1u) < 0, "DG_DrawFrame: read error %d");

	CALL(tcsetattr(STDIN_FILENO, TCSANOW, &oldt), "DG_DrawFrame: tcsetattr error %d");

	/* Flush input buffer to prevent read of previous unread input */
	CALL(tcflush(STDIN_FILENO, TCIFLUSH), "DG_DrawFrame: tcflush error %d");
#else /* defined(OS_WINDOWS) */
	const HANDLE hInputHandle = GetStdHandle(STD_INPUT_HANDLE);
	WINDOWS_CALL(hInputHandle == INVALID_HANDLE_VALUE, "DG_ReadInput: %s");

	/* Disable canonical mode */
	DWORD old_mode, new_mode;
	WINDOWS_CALL(!GetConsoleMode(hInputHandle, &old_mode), "DG_ReadInput: %s");
	new_mode = old_mode;
	new_mode &= ~(ENABLE_ECHO_INPUT | ENABLE_LINE_INPUT);
	WINDOWS_CALL(!SetConsoleMode(hInputHandle, new_mode), "DG_ReadInput: %s");

	DWORD event_cnt;
	WINDOWS_CALL(!GetNumberOfConsoleInputEvents(hInputHandle, &event_cnt), "DG_ReadInput: %s");

	/* ReadConsole is blocking so must manually process events */
	int input_count = 0;
	if (event_cnt) {
		INPUT_RECORD input_records[32];
		WINDOWS_CALL(!ReadConsoleInput(hInputHandle, input_records, 32, &event_cnt), "DG_ReadInput: %s");

		DWORD i;
		for (i = 0; i < event_cnt; i++) {
			if (input_records[i].Event.KeyEvent.bKeyDown && input_records[i].EventType == KEY_EVENT) {
				raw_input_buffer[input_count++] = input_records[i].Event.KeyEvent.uChar.AsciiChar;
				if (input_count == INPUT_BUFFER_LEN - 1u)
					break;
			}
		}
	}

	WINDOWS_CALL(!SetConsoleMode(hInputHandle, old_mode), "DG_ReadInput: %s");
#endif
	/* create input buffer */
	char *raw_input_buf_loc = raw_input_buffer;
	char *input_buf_loc = input_buffer;
	while (*raw_input_buf_loc)
		*input_buf_loc++ = convertToDoomKey(&raw_input_buf_loc);

	/* construct event array */
	int i, j;
	for (i = 0; input_buffer[i]; i++) {
		/* skip duplicates */
		for (j = i + 1; input_buffer[j]; j++) {
			if (input_buffer[i] == input_buffer[j])
				goto LBL_CONTINUE_1;
		}

		/* pressed events */
		for (j = 0; prev_input_buffer[j]; j++) {
			if (input_buffer[i] == prev_input_buffer[j])
				goto LBL_CONTINUE_1;
		}
		*event_buf_loc++ = 0x0100 | input_buffer[i];

	LBL_CONTINUE_1:;
	}

	/* depressed events */
	for (i = 0; prev_input_buffer[i]; i++) {
		for (j = 0; input_buffer[j]; j++) {
			if (prev_input_buffer[i] == input_buffer[j])
				goto LBL_CONTINUE_2;
		}
		*event_buf_loc++ = 0xFF & prev_input_buffer[i];

	LBL_CONTINUE_2:;
	}

	event_buf_loc = event_buffer;
}

```

# Key codes
```cpp

/* 0x00 */ 0x00,
/* 0x01 */ KEY_ESCAPE,
/* 0x02 */ '1',
/* 0x03 */ '2',
/* 0x04 */ '3',
/* 0x05 */ '4',
/* 0x06 */ '5',
/* 0x07 */ '6',
/* 0x08 */ '7',
/* 0x09 */ '8',
/* 0x0a */ '9',
/* 0x0b */ '0',
/* 0x0c */ '-',
/* 0x0d */ '=',
/* 0x0e */ KEY_BACKSPACE,
/* 0x0f */ KEY_TAB,
/* 0x10 */ 'q',
/* 0x11 */ 'w',
/* 0x12 */ 'e',
/* 0x13 */ 'r',
/* 0x14 */ 't',
/* 0x15 */ 'y',
/* 0x16 */ 'u',
/* 0x17 */ 'i',
/* 0x18 */ 'o',
/* 0x19 */ 'p',
/* 0x1a */ '[',
/* 0x1b */ ']',
/* 0x1c */ KEY_ENTER,
/* 0x1d */ KEY_FIRE, /* KEY_RCTRL, */
/* 0x1e */ 'a',
/* 0x1f */ 's',
/* 0x20 */ 'd',
/* 0x21 */ 'f',
/* 0x22 */ 'g',
/* 0x23 */ 'h',
/* 0x24 */ 'j',
/* 0x25 */ 'k',
/* 0x26 */ 'l',
/* 0x27 */ ';',
/* 0x28 */ '\'',
/* 0x29 */ '`',
/* 0x2a */ KEY_RSHIFT,
/* 0x2b */ '\\',
/* 0x2c */ 'z',
/* 0x2d */ 'x',
/* 0x2e */ 'c',
/* 0x2f */ 'v',
/* 0x30 */ 'b',
/* 0x31 */ 'n',
/* 0x32 */ 'm',
/* 0x33 */ ',',
/* 0x34 */ '.',
/* 0x35 */ '/',
/* 0x36 */ KEY_RSHIFT,
/* 0x37 */ KEYP_MULTIPLY,
/* 0x38 */ KEY_LALT,
/* 0x39 */ KEY_USE,
/* 0x3a */ KEY_CAPSLOCK,
/* 0x3b */ KEY_F1,
/* 0x3c */ KEY_F2,
/* 0x3d */ KEY_F3,
/* 0x3e */ KEY_F4,
/* 0x3f */ KEY_F5,
/* 0x40 */ KEY_F6,
/* 0x41 */ KEY_F7,
/* 0x42 */ KEY_F8,
/* 0x43 */ KEY_F9,
/* 0x44 */ KEY_F10,
/* 0x45 */ KEY_NUMLOCK,
/* 0x46 */ 0x0,
/* 0x47 */ 0x0, /* 47 (Keypad-7/Home) */
/* 0x48 */ 0x0, /* 48 (Keypad-8/Up) */
/* 0x49 */ 0x0, /* 49 (Keypad-9/PgUp) */
/* 0x4a */ 0x0, /* 4a (Keypad--) */
/* 0x4b */ 0x0, /* 4b (Keypad-4/Left) */
/* 0x4c */ 0x0, /* 4c (Keypad-5) */
/* 0x4d */ 0x0, /* 4d (Keypad-6/Right) */
/* 0x4e */ 0x0, /* 4e (Keypad-+) */
/* 0x4f */ 0x0, /* 4f (Keypad-1/End) */
/* 0x50 */ 0x0, /* 50 (Keypad-2/Down) */
/* 0x51 */ 0x0, /* 51 (Keypad-3/PgDn) */
/* 0x52 */ 0x0, /* 52 (Keypad-0/Ins) */
/* 0x53 */ 0x0, /* 53 (Keypad-./Del) */
/* 0x54 */ 0x0, /* 54 (Alt-SysRq) on a 84+ key keyboard */
/* 0x55 */ 0x0,
/* 0x56 */ 0x0,
/* 0x57 */ 0x0,
/* 0x58 */ 0x0,
/* 0x59 */ 0x0,
/* 0x5a */ 0x0,
/* 0x5b */ 0x0,
/* 0x5c */ 0x0,
/* 0x5d */ 0x0,
/* 0x5e */ 0x0,
/* 0x5f */ 0x0,
/* 0x60 */ 0x0,
/* 0x61 */ 0x0,
/* 0x62 */ 0x0,
/* 0x63 */ 0x0,
/* 0x64 */ 0x0,
/* 0x65 */ 0x0,
/* 0x66 */ 0x0,
/* 0x67 */ KEY_UPARROW,
/* 0x68 */ 0x0,
/* 0x69 */ KEY_LEFTARROW,
/* 0x6a */ KEY_RIGHTARROW,
/* 0x6b */ 0x0,
/* 0x6c */ KEY_DOWNARROW,
/* 0x6d */ 0x0,
/* 0x6e */ 0x0,
/* 0x6f */ 0x0,
/* 0x70 */ 0x0,
/* 0x71 */ 0x0,
/* 0x72 */ 0x0,
/* 0x73 */ 0x0,
/* 0x74 */ 0x0,
/* 0x75 */ 0x0,
/* 0x76 */ 0x0,
/* 0x77 */ 0x0,
/* 0x78 */ 0x0,
/* 0x79 */ 0x0,
/* 0x7a */ 0x0,
/* 0x7b */ 0x0,
/* 0x7c */ 0x0,
/* 0x7d */ 0x0,
/* 0x7e */ 0x0,
/* 0x7f */ KEY_FIRE, //KEY_RCTRL,
```

# Random number
```cpp
 long now() {
     auto now = std::chrono::high_resolution_clock::now();
     long long now_in_ns = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
     return now_in_ns;
 }
```

# Level structure
```
<level name>
<level difficulty>
<player spawnpoint>
<count objects>
<objects array>
```