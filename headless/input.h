/* Called by the front end (SDL on Android) between frames. */
void input_key(int dik, int vk, int down);
void input_pointer(int x, int y); /* in 640x480 game coordinates */
void input_button(int down);
