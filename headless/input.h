/* Called by the front end (SDL on Android) between frames. */
void input_key(int dik, int vk, int down);
void input_pointer(int x, int y); /* in 640x480 game coordinates */
void input_button(int down);
void input_accept_button(int down); /* the pad's A: Enter in menus, boost fill while driving */
int input_boost_fill(void);
int input_driving(void); /* the player's pod is being controlled */
void port_player_driving(void);     /* called by the game */
void port_boost_started(void);
void input_strength(int dik, float amount); /* 0..1: how far a stick is pushed towards this key */
