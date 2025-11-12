
extern "C"
{
	struct lua_State;

	int luaopen_sdplua(lua_State *L);

	int luaopen_sdpluapatch(lua_State *L);
}
