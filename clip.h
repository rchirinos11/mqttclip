// Obtain data from clipboard under Wayland
// Using wl-clipboard/wl-paste
char *get_clipboard();

// Obtain data from clipboard under Wayland
// Using wl-clipboard/wl-copy
int update_clipboard(char *text);
