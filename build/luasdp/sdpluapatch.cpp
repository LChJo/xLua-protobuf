#define LUA_LIB
#include <string>
#include <tuple>
#include "sol/sol.hpp"
#include "sdp/Sdp.h"
#include "sdp/SdpTypeId.h"
#include "sdp/SdpPatch.h"

using namespace mfw;
using namespace mfw::sdp;

static std::tuple<int, sol::table> getTypeDesc(sol::object descObject)
{
	auto type = descObject.get_type();
	if (type == sol::type::number)
	{
		return std::make_tuple(descObject.as<int>(), sol::table{});
	}
	else
	{
		auto table = descObject.as<sol::table>();
		int typeId = table["TypeId"];
		return std::make_tuple(typeId, table);
	}
}

template <typename Key>
static std::tuple<sol::table, bool> createTableFieldIfNil(sol::table& table, Key key, sol::table& fieldDesc)
{
	auto val        = table.get<sol::table>(key);
	auto existed    = true;
	if (!val)
	{
		sol::table meta    = fieldDesc[sol::metatable_key];
		val                = meta["__call"](fieldDesc);
		existed            = false;
	}
	return std::make_tuple(val, existed);
}

template <typename KeyType>
struct SdpLuaValuePatchReader
{
	sol::table& table;
	KeyType key;
	const uint32_t tag;
	const bool required;
	const sol::object& fieldTypeObject;

	template <typename Reader>
	void visit(Reader& reader, bool withOpt);
};

struct SdpLuaVectorPatchReader
{
	sol::table& table;
	const sol::object& innerTypeObject;

	template <typename Reader>
	void visit(Reader& reader, uint32_t tag, bool require, const char* /* name */)
	{
		SdpLuaValuePatchReader<uint32_t> valueReader{ table, (uint32_t)table.size() + 1, 0, require, innerTypeObject };
		valueReader.visit(reader, require);
	}

	void eraseFrom(uint32_t index)
	{
		for (auto i = table.size(); i > index; --i)
		{
			table[i] = nullptr;
		}
	}

	template <typename Reader>
	void mergePatch(Reader& reader, int index)
	{
		SdpLuaValuePatchReader<uint32_t> valueReader{ table, (uint32_t)index + 1, 0, false, innerTypeObject };
		valueReader.visit(reader, true);
	}
};

struct SdpLuaMapPatchReader
{
	sol::table& table;
	const sol::object& keyTypeObject;
	const sol::object& valueTypeObject;

	template <typename Reader>
	sol::object readKey(Reader& reader)
	{
		auto tag = 0;
		auto require = false;
		int fieldType;
		std::tie(fieldType, std::ignore) = getTypeDesc(keyTypeObject);
		switch (fieldType)
		{
		case SdpType_Bool:
		{
			bool newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), newval);
		}
		break;
		case SdpType_Char:
		case SdpType_Int8:
		case SdpType_UInt8:
		case SdpType_Int16:
		case SdpType_UInt16:
		case SdpType_Int32:
		case SdpType_UInt32:
		{
			int32_t newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), newval);
		}
		break;
		case SdpType_Int64:
		{
			int64_t newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), std::to_string(newval));
		}
		break;
		case SdpType_UInt64:
		{
			uint64_t newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), std::to_string(newval));
		}
		break;
		case SdpType_Float:
		{
			float newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), newval);
		}
		break;
		case SdpType_Double:
		{
			double newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), newval);
		}
		break;
		case SdpType_String:
		{
			std::string newval{};
			reader.visit(tag, require, nullptr, newval);
			return sol::make_object(table.lua_state(), newval);
		}
		break;
		default:
		{
			return sol::make_object(table.lua_state(), sol::lua_nil);
		}
		break;
		}
	}

	template <typename Reader>
	void visit(Reader& reader, uint32_t tag, bool require, const char* /* name */)
	{
		auto key = readKey(reader);
		if (key)
		{
			SdpLuaValuePatchReader<decltype(key)> valueReader{ table, key, 0, require, valueTypeObject };
			valueReader.visit(reader, true);
		}
	}

	template <typename Reader>
	void erase(Reader& reader)
	{
		auto key = readKey(reader);
		if (key)
		{
			table[key] = nullptr;
		}
	}
};

struct SdpLuaStructPatchReader
{
	sol::table& table;
	sol::table& typeDesc;

	template <typename Reader>
	void visit(Reader& reader, bool withOpt)
	{
		auto definition = typeDesc.get<sol::table>("Definition");
		auto fieldNum = definition.size();
		for (auto i = 1u; i <= fieldNum; ++i)
		{
			auto name            = definition.get<std::string>(i);
			auto fieldInfo       = definition.get<sol::table>(name);
			auto tag             = fieldInfo.get<uint32_t>(1);
			auto required        = fieldInfo.get<int>(2);
			auto fieldTypeObject = fieldInfo.get<sol::object>(3);

			SdpLuaValuePatchReader<const std::string&> valueReader{ table, name, tag, required != 0, fieldTypeObject };
			valueReader.visit(reader, withOpt);
		}
	}
};


template <typename Key>
template <typename Reader>
void SdpLuaValuePatchReader<Key>::visit(Reader& reader, bool withOpt)
{
	auto fieldType = 0;
	sol::table fieldTypeTable{};
	std::tie(fieldType, fieldTypeTable) = getTypeDesc(fieldTypeObject);

	switch (fieldType)
	{
	case SdpType_Bool:
	{
		bool newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = newval;
		}
	}
	break;
	case SdpType_Char:
	case SdpType_Int8:
	case SdpType_UInt8:
	case SdpType_Int16:
	case SdpType_UInt16:
	case SdpType_Int32:
	case SdpType_UInt32:
	{
		int64_t newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = newval;
		}
	}
	break;
	case SdpType_Int64:
	{
		int64_t newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = std::to_string(newval);
		}
	}
	break;
	case SdpType_UInt64:
	{
		uint64_t newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = std::to_string(newval);
		}
	}
	break;
	case SdpType_Float:
	{
		float newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = newval;
		}
	}
	break;
	case SdpType_Double:
	{
		double newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = newval;
		}
	}
	break;
	case SdpType_String:
	{
		std::string newval{};
		if (reader.visit(tag, required, nullptr, newval))
		{
			table[key] = newval;
		}
	}
	break;
	case SdpType_Vector:
	{
		sol::table val;
		bool existed;
		std::tie(val, existed) = createTableFieldIfNil(table, key, fieldTypeTable);

		sol::object innerTypeObject = fieldTypeTable["InnerType"];
		SdpVectorProxy<SdpLuaVectorPatchReader> proxy{ { val, innerTypeObject } };
		if (reader.visit(tag, required, nullptr, proxy) && !existed)
		{
			table[key] = val;
		}
	}
	break;
	case SdpType_Map:
	{
		sol::table val;
		bool existed;
		std::tie(val, existed) = createTableFieldIfNil(table, key, fieldTypeTable);

		sol::object keyTypeObject   = fieldTypeTable["KeyType"];
		sol::object valueTypeObject = fieldTypeTable["ValType"];
		SdpMapProxy<SdpLuaMapPatchReader> proxy{ { val, keyTypeObject, valueTypeObject } };
		if (reader.visit(tag, required, nullptr, proxy) && !existed)
		{
			table[key] = val;
		}
	}
	break;
	case SdpType_Struct:
	{
		sol::table val;
		bool existed;
		std::tie(val, existed) = createTableFieldIfNil(table, key, fieldTypeTable);

		SdpStructProxy<SdpLuaStructPatchReader> proxy{ { val, fieldTypeTable } };
		if (reader.visit(tag, required, nullptr, proxy) && !existed)
		{
			table[key] = val;
		}
	}
	break;
	}
}


sol::object unpackFunc(const std::string& data, sol::table table, sol::table typeDesc)
{
	try
	{
		SdpUnpacker unpacker{ data };
		SdpLuaStructPatchReader reader{ table, typeDesc };
		SdpStructProxy<SdpLuaStructPatchReader> proxy{ reader };
		unpacker.unpack(proxy);
		return table.as<sol::object>();
	}
	catch (std::exception &e)
	{
		return sol::make_object(table.lua_state(), std::make_tuple(sol::lua_nil, e.what()));
	}
};

int unpack(lua_State* L)
{
	return sol::c_call<sol::wrap<decltype(&unpackFunc), &unpackFunc>>(L);
}

#if 0
extern "C"
{

	LUALIB_API int luaopen_sdpluapatch(lua_State *L)
	{

		sol::state_view lua(L);
		sol::table sdplua = lua["sdplua"];
		sdplua["unpackPatch"] = [](const string& data, sol::table table, sol::table typeDesc)
		{
			try
			{
				SdpPatchMerge merge{ data };
				SdpLuaStructPatchReader reader{ table, typeDesc };
				SdpStructProxy<SdpLuaStructPatchReader> proxy{ reader };
				merge.mergePatch(proxy);
				return table.as<sol::object>();
			}
			catch (std::exception &e)
			{
				return sol::make_object(table.lua_state(), make_tuple(sol::lua_nil, e.what()));
			}
		};
		return 1;
	}
}
#endif
