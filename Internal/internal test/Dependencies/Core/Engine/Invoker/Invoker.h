#pragma once

#include "Spoof_Call.h"

#include <Windows.h>
#include <iostream>
#include <fstream>

// scrThread.h

class scrNativeCallContext
{
protected:
    void* m_pReturn;
    uint32_t m_nArgCount;
    void* m_pArgs;

    uint32_t m_nDataCount;

public:
    template<typename T>
    inline T GetArgument( int idx )
    {
        intptr_t* arguments = (intptr_t*)m_pArgs;

        return *(T*)&arguments[idx];
    }

    inline void* GetArgumentBuffer( )
    {
        return m_pArgs;
    }

    template<typename T>
    inline void SetResult( int idx, T value )
    {
        intptr_t* returnValues = (intptr_t*)m_pReturn;

        *(T*)&returnValues[idx] = value;
    }

    inline int GetArgumentCount( )
    {
        return m_nArgCount;
    }

    template<typename T>
    inline T GetResult( int idx )
    {
        intptr_t* returnValues = (intptr_t*)m_pReturn;

        return *(T*)&returnValues[idx];
    }

    inline void SetVectorResults( ) {}
};


// scrEngine.h

class NativeContext :
    public scrNativeCallContext //rage::scrNativeCallContext
{
private:
    // Configuration
    enum
    {
        MaxNativeParams = 16, // 32 - ??
        ArgSize = 4, // 8 - ??
    };

    // Anything temporary that we need
    uint8_t m_TempStack[MaxNativeParams * ArgSize];

public:
    inline NativeContext( )
    {
        m_pArgs = &m_TempStack;
        m_pReturn = &m_TempStack;        // It's okay to point both args and return at 
                                         // the same pointer. The game should handle this.
        m_nArgCount = 0;
        m_nDataCount = 0;

        memset( m_TempStack, 0, sizeof( m_TempStack ) );
    }

    template <typename T>
    inline void Push( T value )
    {
        static_assert(sizeof( T ) <= ArgSize, "Argument has an invalid size");

        if constexpr (sizeof( T ) < ArgSize)
        {
            // Ensure we don't have any stray data
            *reinterpret_cast<uintptr_t*>(m_TempStack + ArgSize * m_nArgCount) = 0;
        }

        *reinterpret_cast<T*>(m_TempStack + ArgSize * m_nArgCount) = value;
        m_nArgCount++;
    }

    template <typename T>
    inline T GetResult( )
    {
        return *reinterpret_cast<T*>(m_TempStack);
    }
};

using NativeHandler = void(*)(scrNativeCallContext* context);

using GetNativeHandler_t = NativeHandler(*)(int64_t hash);
using CallNativeHandler_t = void(*)(NativeContext*);

class NativeInvoke
{
public:

    template<uint64_t Hash, typename R, typename... Args>
    static inline R Invoke( Args... args )
    {
        NativeContext cxt;
        (cxt.Push( args ), ...);

        _call( &cxt, Hash );

        cxt.SetVectorResults( ); // ??? Does nothing lol

        if constexpr (!std::is_void_v<R>)
        {
            return cxt.GetResult<R>( );
        }

        return R{}; 
    }

    static inline void dumpMappingCache( ) {

        //std::ofstream file;
        //file.open("" );

        //if (!file)
        //    return;

        //for (int i = 0; i < sizeof( NativeHash ) / sizeof( *NativeHash ); i += 2) {

        //    auto addr = GetNativeHandler( NativeHash[i] );

        //    file << std::hex << "Hash : 0x" << NativeHash[i] << " Entry : 0x" << addr << std::endl;
        //}
        //file.close( );

        //std::cout << "Finished dumping Entry-points, !!" << std::endl;
    }

private:
    // maybe undetected who knows?
    static inline void _call( NativeContext* context, __int64 Hash ) {

        auto Target_Handler = GetNativeHandler( Hash );

        uintptr_t codecave = reinterpret_cast<uintptr_t>(GetModuleHandleA( nullptr )) + 0xA4A7B9;
        if (!codecave)
            return;

        if (*(unsigned char*)codecave == 0x90) {

            *(unsigned char*)codecave = 0xFF;
            *(unsigned char*)(codecave + 1) = 0x23;
        }

        if (Target_Handler)
            spoof_call<void, scrNativeCallContext*>( reinterpret_cast<void*>(codecave), Target_Handler, static_cast<scrNativeCallContext*>(context) );
    }

    static inline NativeHandler GetNativeHandler( __int64 Hash ) {

        auto mdl = GetModuleHandleA( "rage-scripting-five.dll" );
        if (!mdl)
            return 0;

        auto HandlerAddress = GetProcAddress( mdl, "?GetNativeHandler@scrEngine@rage@@SAP6AXPEAVscrNativeCallContext@2@@Z_K@Z" );
        if (!HandlerAddress)
            return 0;

        uintptr_t codecave = reinterpret_cast<uintptr_t>(GetModuleHandleA( nullptr )) + 0xA4A7B9;
        if (!codecave)
            return 0;

        if (*(unsigned char*)codecave == 0x90) {

            *(unsigned char*)codecave = 0xFF;
            *(unsigned char*)(codecave + 1) = 0x23;
        }

        auto Target = spoof_call<NativeHandler, int64_t>( reinterpret_cast<void*>(codecave), reinterpret_cast<GetNativeHandler_t>(HandlerAddress), Hash );

        return Target;
    }

};