/* The experiment menu shares its selector order with the map tools.
 * Retain a private menu table. Its original translation unit is unknown. */
#define WIN_WALL_TOOL_MENU 0xc00
#define WIN_SCENT_TOOL_MENU 0xd00
#define WIN_KILL_TOOL_MENU 0xe00
#define WIN_DIG_TOOL_MENU 0xf00
#define WIN_ANT_TOOL_MENU 0x1000
#define WIN_FOOD_TOOL_MENU 0x1100

int __based(__segname("DGROUP")) openSub = -1;
static int __based(__segname("DGROUP")) subMenus[8] = {
    -1, WIN_WALL_TOOL_MENU, WIN_DIG_TOOL_MENU, WIN_ANT_TOOL_MENU,
    WIN_FOOD_TOOL_MENU, WIN_SCENT_TOOL_MENU, WIN_KILL_TOOL_MENU, -1
};
