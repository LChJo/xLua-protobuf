#ifndef _MFW_SDP_PATCH_H_
#define _MFW_SDP_PATCH_H_

#include "Sdp.h"
#include <iostream>
namespace mfw
{

enum SdpPatchOperType
{
	SdpPatchOperType_Add		= 1,
	SdpPatchOperType_Del		= 2,
	SdpPatchOperType_Patch		= 3,
};


class SdpPatchBuilder : public SdpPacker
{
public:
	// redirection
	template <typename T>
	void visitDiff(uint32_t tag, const T &new_val,  const T &old_val)
	{
		packPatch(tag, new_val, old_val);
	}

	// packPatching interface
	template <typename T>
	void packPatch(const T &new_val, const T& old_val)
	{
		packPatch(0, new_val, old_val);
	}

	void packPatch(uint32_t tag, bool new_val, bool old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, char new_val, char old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, int8_t new_val, int8_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, uint8_t new_val, uint8_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, int16_t new_val, int16_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, uint16_t new_val, uint16_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, int32_t new_val, int32_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, uint32_t new_val, uint32_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, int64_t new_val, int64_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, uint64_t new_val, uint64_t old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}

	void packPatch(uint32_t tag, float new_val, float old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}

	void packPatch(uint32_t tag, double new_val, double old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	void packPatch(uint32_t tag, const std::string &new_val, const std::string &old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}
	template <typename Alloc>
    void packPatch(uint32_t tag, const std::vector<char, Alloc> &new_val, const std::vector<char, Alloc> &old_val)
	{
        if (new_val != old_val)
        {
            pack(tag, false, new_val);
        }
	}

	template <typename T, typename Alloc>
    void packPatch(uint32_t tag, const std::vector<T, Alloc> &new_val, const std::vector<T, Alloc> &old_val)
    {
        // 统计变化个数
        uint32_t iChangeSize = 0;
        for (uint32_t i = 0; i < new_val.size(); ++i)
        {
            if (i >= old_val.size() || old_val[i] != new_val[i])
            {
                ++iChangeSize;
            }
        }
        if (old_val.size() > new_val.size())
        {
            ++iChangeSize;
        }

        if (iChangeSize != 0)
        {
            // 存在变化
            packHeader(tag, SdpPackDataType_Vector);
            packNumber(iChangeSize);

            for (uint32_t i = 0; i < new_val.size(); ++i)
            {
                if (i >= old_val.size())
                {
                    // 新值的索引更大，新增
                    packOperType(SdpPatchOperType_Add);
                    pack(new_val[i]);
                }
                else if (old_val[i] != new_val[i])
                {
                    // 值变化
                    packOperType(SdpPatchOperType_Patch);
                    packNumber(i);
                    packPatch(0, new_val[i], old_val[i]);
                }
            }

            // 剩下的del,  只需要一个起始index
            if (old_val.size() > new_val.size())
            {
                // 删除多余的值
                packOperType(SdpPatchOperType_Del);
                packNumber(new_val.size());
            }
        }

    }

	template <typename Key, typename Value, typename Compare, typename Alloc>
    void packPatch(uint32_t tag, const std::map<Key, Value, Compare, Alloc> &new_val, const std::map<Key, Value, Compare, Alloc> &old_val)
    {
        // 统计变更次数
		typedef typename std::map<Key, Value, Compare, Alloc>::const_iterator ConstIter;
        uint32_t iChangeSize = 0;
        for (ConstIter itNew = new_val.begin(); itNew != new_val.end(); ++itNew)
        {
			ConstIter itOld = old_val.find(itNew->first);
            if (itOld == old_val.end() || itNew->second != itOld->second)
            {
                ++iChangeSize;
            }
        }
        for (ConstIter itOld = old_val.begin(); itOld != old_val.end(); ++itOld)
        {
            if (new_val.find(itOld->first) == new_val.end())
			{
                ++iChangeSize;
			}
        }

        if (iChangeSize != 0)
        {
            // 有变更， 开始pack变更内容
            packHeader(tag, SdpPackDataType_Map);
            packNumber(iChangeSize);

            for (ConstIter itNew = new_val.begin(); itNew != new_val.end(); ++itNew)
            {
                ConstIter itOld = old_val.find(itNew->first);
                if (itOld == old_val.end())
                {
                    // 新增加的值
                    packOperType(SdpPatchOperType_Add);
                    pack(itNew->first);
                    pack(itNew->second);
                }
                else if (itNew->second != itOld->second)
                {
                    // 值有变更
                    packOperType(SdpPatchOperType_Patch);
                    pack(itNew->first);
                    packPatch(0, itNew->second, itOld->second);
                }

            }

            // 已经不在的， 删除
            for (ConstIter itOld = old_val.begin(); itOld != old_val.end(); ++itOld)
            {
                if (new_val.find(itOld->first) == new_val.end())
                {
                    packOperType(SdpPatchOperType_Del);
                    pack(itOld->first);
                }
            }
        }
	}

	template <typename T>
	void packPatch(uint32_t tag, const T &new_val, const T&old_val)
    {
		std::string::size_type size1 = m_data.size();
		packHeader(tag, SdpPackDataType_StructBegin);
		std::string::size_type size2 = m_data.size();

        new_val.visitDiff(*this, old_val);

		if (size2 == m_data.size())
		{
			// 没有值变化
			m_data.resize(size1);
		}
		else
		{
			// 有值变化
			packHeader(0, SdpPackDataType_StructEnd);
		}
    }

private:
    void packOperType(uint8_t opType)
    {
        packData(&opType, 1);
    }
};

class SdpPatchMerge : public SdpUnpacker
{
public:
	SdpPatchMerge():SdpUnpacker() {}
	explicit SdpPatchMerge(const std::string &data) : SdpUnpacker(data){}
	explicit SdpPatchMerge(const std::vector<char> &vData) : SdpUnpacker(vData){}
	SdpPatchMerge(const void *data, uint32_t size): SdpUnpacker(data, size)  {}

	// redirection
	template <typename T>
	bool visit(uint32_t tag, bool /*require*/, const char *name, T &val)
	{
		return mergePatch(tag, name, val);
	}

	template <typename T>
	bool mergePatch(T &val)
	{
		return mergePatch(0,  NULL, val);
	}

	bool mergePatch(uint32_t tag, const char *name, bool &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, char &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, int8_t &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, uint8_t &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, int16_t &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, uint16_t &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, int32_t &val)
	{
        return unpack(tag, false, name, val);
	}
    bool mergePatch(uint32_t tag, const char *name, uint32_t&val)
    {
        return unpack(tag, false, name, val);
    }

	bool mergePatch(uint32_t tag, const char *name, int64_t &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, uint64_t &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, float &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, double &val)
	{
        return unpack(tag, false, name, val);
	}
	bool mergePatch(uint32_t tag, const char *name, std::string &val)
	{
        return unpack(tag, false, name, val);
	}

	template <typename Alloc>
	bool mergePatch(uint32_t tag, const char *name, std::vector<char, Alloc> &val)
	{
        return unpack(tag, false, name, val);
	}

	template <typename T, typename Alloc>
	bool mergePatch(uint32_t tag, const char *name, std::vector<T, Alloc> &val)
	{
		_SDPUNPACKER_EXCEPT_TRY_
		if (skipToTag(tag, false))
		{
			SdpPackDataType type;
			unpackHeader(tag, type);
			if (type == SdpPackDataType_Vector)
			{
				uint32_t size;
				unpackNumber(size);
				for (uint32_t i = 0; i < size; ++i)
				{

                    // add, del 都有顺序， 要特别注意
                    SdpPatchOperType opType;
                    unpackOperType(opType);
                    if (opType == SdpPatchOperType_Add)
                    {
                        // 判断错误， throw
                        T data;
                        unpack(data);
                        val.push_back(data);
                    }
                    else if (opType == SdpPatchOperType_Del)
                    {
                        // 判断错误， throw
                        uint32_t index;
                        unpackNumber(index);
                        val.erase(val.begin() + index, val.end());
                    }
                    else if (opType == SdpPatchOperType_Patch)
                    {
                        // 判断错误， throw
                        uint32_t index;
                        unpackNumber(index);
					    mergePatch(val[index]);
                    }
				}
			}
			else
			{
				throwIncompatiableType(type);
			}
			return true;
		}
		return false;
		_SDPUNPACKER_EXCEPT_CATCH_THROW_
	}

	template <typename Key, typename Value, typename Compare, typename Alloc>
	bool mergePatch(uint32_t tag, const char *name, std::map<Key, Value, Compare, Alloc> &val)
	{
		_SDPUNPACKER_EXCEPT_TRY_
		if (skipToTag(tag, false))
		{
			SdpPackDataType type;
			unpackHeader(tag, type);
			if (type == SdpPackDataType_Map)
			{
				uint32_t size;
				unpackNumber(size);
				for (uint32_t i = 0; i < size; ++i)
				{
                    // add, del 都有顺序， 要特别注意
                    SdpPatchOperType opType;
                    unpackOperType(opType);
					Key key = Key();
                    if (opType == SdpPatchOperType_Add)
                    {
                        // TODO 判断错误， throw
                        unpack(key);
                        Value &value = val[key];
                        unpack(value);
                    }
                    else if (opType == SdpPatchOperType_Del)
                    {
                        //  TODO 判断错误， throw
                        unpack(key);
                        val.erase(key);
                    }
                    else if (opType == SdpPatchOperType_Patch)
                    {
                        unpack(key);
                        Value &value = val[key];
					    mergePatch(value);
                    }
				}
			}
			else
			{
				throwIncompatiableType(type);
			}
			return true;
		}
		return false;
		_SDPUNPACKER_EXCEPT_CATCH_THROW_
	}

	template <typename T>
	bool mergePatch(uint32_t tag,  const char *name, T &val)
	{
		_SDPUNPACKER_EXCEPT_TRY_
		if (skipToTag(tag, false))
		{
			SdpPackDataType type;
			unpackHeader(tag, type);
			if (type == SdpPackDataType_StructBegin)
			{
				val.visit(*this, true); // with all optional field
				skipToStructEnd();
			}
			else
			{
				throwIncompatiableType(type);
			}
			return true;
		}
		return false;
		_SDPUNPACKER_EXCEPT_CATCH_THROW_
	}

	template <typename T>
	bool mergePatch(uint32_t tag, const char *name, SdpVectorProxy<T> &val)
	{
		_SDPUNPACKER_EXCEPT_TRY_
		if (skipToTag(tag, false))
		{
			SdpPackDataType type;
			unpackHeader(tag, type);
			if (type == SdpPackDataType_Vector)
			{
				uint32_t size;
				unpackNumber(size);
				for (uint32_t i = 0; i < size; ++i)
				{

                    // add, del 都有顺序， 要特别注意
                    SdpPatchOperType opType;
                    unpackOperType(opType);
                    if (opType == SdpPatchOperType_Add)
                    {
                        // 判断错误， throw
                        val.under.visit(static_cast<SdpUnpacker&>(*this), 0, true, NULL);
                    }
                    else if (opType == SdpPatchOperType_Del)
                    {
                        // 判断错误， throw
                        uint32_t index;
                        unpackNumber(index);
						val.under.eraseFrom(index);
                    }
                    else if (opType == SdpPatchOperType_Patch)
                    {
                        // 判断错误， throw
                        uint32_t index;
                        unpackNumber(index);
						val.under.mergePatch(*this, index);
					    //mergePatch(val[index]);
                    }
				}
			}
			else
			{
				throwIncompatiableType(type);
			}
			return true;
		}
		return false;
		_SDPUNPACKER_EXCEPT_CATCH_THROW_
	}

	template <typename T>
	bool mergePatch(uint32_t tag, const char *name, SdpMapProxy<T> &val)
	{
		_SDPUNPACKER_EXCEPT_TRY_
		if (skipToTag(tag, false))
		{
			SdpPackDataType type;
			unpackHeader(tag, type);
			if (type == SdpPackDataType_Map)
			{
				uint32_t size;
				unpackNumber(size);
				for (uint32_t i = 0; i < size; ++i)
				{
                    // add, del 都有顺序， 要特别注意
                    SdpPatchOperType opType;
                    unpackOperType(opType);
                    if (opType == SdpPatchOperType_Add)
                    {
                        // TODO 判断错误， throw
                        val.under.visit(static_cast<SdpUnpacker&>(*this), 0, true, NULL);
                    }
                    else if (opType == SdpPatchOperType_Del)
                    {
                        //  TODO 判断错误， throw
						val.under.erase(*this);
                    }
                    else if (opType == SdpPatchOperType_Patch)
                    {
                        val.under.visit(*this, 0, true, NULL);
                    }
				}
			}
			else
			{
				throwIncompatiableType(type);
			}
			return true;
		}
		return false;
		_SDPUNPACKER_EXCEPT_CATCH_THROW_
	}

	template <typename T>
	bool mergePatch(uint32_t tag,  const char *name, SdpStructProxy<T> &val)
	{
		_SDPUNPACKER_EXCEPT_TRY_
		if (skipToTag(tag, false))
		{
			SdpPackDataType type;
			unpackHeader(tag, type);
			if (type == SdpPackDataType_StructBegin)
			{
				val.under.visit(*this, true); // with all optional field
				skipToStructEnd();
			}
			else
			{
				throwIncompatiableType(type);
			}
			return true;
		}
		return false;
		_SDPUNPACKER_EXCEPT_CATCH_THROW_
	}
	void skipField(SdpPackDataType type)
	{
		switch (type)
		{
		case SdpPackDataType_Integer_Positive:
		case SdpPackDataType_Integer_Negative:
		case SdpPackDataType_Float:
		case SdpPackDataType_Double:
			{
				uint64_t val;
				unpackNumber(val);
			}
			break;
		case SdpPackDataType_String:
			{
				uint32_t size;
				unpackNumber(size);
				skip(size);
			}
			break;
		case SdpPackDataType_Vector:
			{
				uint32_t size;
				unpackNumber(size);
				for (uint32_t i = 0; i < size; ++i)
				{
                    SdpPatchOperType opType;
                    unpackOperType(opType);
                    if (opType == SdpPatchOperType_Patch)
                    {
                        skipFieldPatch();
                    }
                    else if (opType == SdpPatchOperType_Add)
                    {
                        SdpUnpacker::skipField();
                    }
                    else if (opType == SdpPatchOperType_Del)
                    {
                        uint32_t val;
                        unpackNumber(val);
                    }
				}
			}
			break;
		case SdpPackDataType_Map:
			{
				uint32_t size;
				unpackNumber(size);
				for (uint32_t i = 0; i < size; ++i)
				{
                    SdpPatchOperType opType;
                    unpackOperType(opType);
                    if (opType == SdpPatchOperType_Patch)
                    {
                        SdpUnpacker::skipField();
                        skipFieldPatch();
                    }
                    else if (opType == SdpPatchOperType_Add)
                    {
                        SdpUnpacker::skipField();
                        SdpUnpacker::skipField();
                    }
                    else if (opType == SdpPatchOperType_Del)
                    {
                        SdpUnpacker::skipField();
                    }
				}
			}
			break;
		case SdpPackDataType_StructBegin:
			skipToStructEnd();
			break;
		case SdpPackDataType_StructEnd:
			break;
		default:
			throwUnknowDataType(type);
			break;
		}
	}

private:
    void unpackOperType(SdpPatchOperType &opType)
    {
        checksize(1);
        opType = static_cast<SdpPatchOperType>(m_data[m_pos]);
		m_pos += 1;
    }
	void skipFieldPatch()
	{
		uint32_t curtag;
		SdpPackDataType curtype;
		unpackHeader(curtag, curtype);
        SdpPatchMerge::skipField(curtype);
	}
};

};// end namespace mfw
#endif
