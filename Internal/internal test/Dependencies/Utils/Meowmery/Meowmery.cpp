#include "Meowmery.h"


uintptr_t find_pattern_ex( uintptr_t base, const char* pattern, size_t index ) {
    static auto pattern_to_byte = []( const char* pattern )
        {
            auto       bytes = std::vector<int>{};
            const auto start = const_cast<char*>(pattern);
            const auto end = const_cast<char*>(pattern) + strlen( pattern );

            for (auto current = start; current < end; ++current)
            {
                if (*current == '?')
                {
                    ++current;
                    if (*current == '?')
                        ++current;
                    bytes.push_back( -1 );
                }
                else
                    bytes.push_back( strtoul( (const char*)current, &current, 16 ) );
            }
            return bytes;
        };

    const auto dosHeader = (PIMAGE_DOS_HEADER)base;
    const auto ntHeaders = (PIMAGE_NT_HEADERS)((std::uint8_t*)base + dosHeader->e_lfanew);

    const auto sizeOfImage = ntHeaders->OptionalHeader.SizeOfImage;
    auto  pattern_bytes = pattern_to_byte( pattern );

    base += 0x13000;

    const auto scan_bytes = reinterpret_cast<std::uint8_t*>(base);

    const auto s = pattern_bytes.size( );
    const auto d = pattern_bytes.data( );

    size_t nFoundResults = 0;

    for (auto i = 0ul; i < sizeOfImage - s; ++i)
    {
        bool found = true;

        for (auto j = 0ul; j < s; ++j)
        {
            if (scan_bytes[i + j] != d[j] && d[j] != -1)
            {
                found = false;
                break;
            }
        }
        if (found)
        {
            if (index != 0)
            {
                if (nFoundResults < index)
                {
                    nFoundResults++;
                    found = false;
                }
                else
                    return reinterpret_cast<uint64_t>( &scan_bytes[i] );
            }
            else
                return reinterpret_cast<uint64_t>( &scan_bytes[i] );
        }
    }
    return NULL;
}

uintptr_t relative( uintptr_t base, int length )
{
    if (!base)
        return 0;

    int32_t relativeOffset = *reinterpret_cast<int32_t*>(base + length - 4);
    return base + length + relativeOffset;
}

uintptr_t Meowmery::Scan( const char* mod, const char* pattern, int length, size_t index ) {

    auto mdl = GetModuleHandleA( mod );

	if (!mdl)
		return 0;

	auto ret = find_pattern_ex( (uintptr_t)mdl, pattern, index );

    if ( length != 0)
		ret = relative( ret, length );

    if (!ret)
        return 0;

    return ret;
}

int Meowmery::Retreive_Build( ) {

	auto ptr = Scan( nullptr, "80 3D ? ? ? ? 00 0F 57 C0 48", 0 );

	if (!ptr)
		return 0;

    std::string buildStr;

    // Resolve
    {
        int32_t rel = *reinterpret_cast<int32_t*>(ptr + 2);
        uintptr_t resolved = ptr + 7 + rel;

        buildStr = reinterpret_cast<char*>(resolved);

        if (buildStr.empty( ))
            return 0;
    }

	auto splitIndex = buildStr.find( "-dev" );
	if (splitIndex == buildStr.npos)
		return 0;

    versionIdx = std::stoi( buildStr.substr( 0, splitIndex ) );

    if (!versionIdx)
        return 0;

    return versionIdx;
}