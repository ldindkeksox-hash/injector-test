#pragma once

#include "Includes.h"

#pragma pack(push, 0x10)
namespace rage {

	class vector2
	{
	public:
		float x, y;

		constexpr vector2( float x, float y ) :
			x( x ),
			y( y )
		{
		}

		constexpr vector2( ) :
			x( ),
			y( )
		{
		}

	};

	class alignas(16) vector3
	{
	public:
		float x, y, z;

	public:
		constexpr vector3( float x, float y, float z ) :
			x( x ),
			y( y ),
			z( z )
		{
		}

		constexpr vector3( ) :
			x( ),
			y( ),
			z( )
		{
		}

		bool operator==( const vector3& other ) const
		{
			return this->x == other.x && this->y == other.y && this->z == other.z;
		}

		template<typename T>
		bool operator!=( const vector3& other ) const
		{
			return this->x != other.x || this->y != other.y || this->z != other.z;
		}

		vector3 operator+( const vector3& other ) const
		{
			vector3 vec;
			vec.x = this->x + other.x;
			vec.y = this->y + other.y;
			vec.z = this->z + other.z;
			return vec;
		}

		vector3 operator-( const vector3& other ) const
		{
			vector3 vec;
			vec.x = this->x - other.x;
			vec.y = this->y - other.y;
			vec.z = this->z - other.z;
			return vec;
		}

		vector3 operator*( const vector3& other ) const
		{
			vector3 vec;
			vec.x = this->x * other.x;
			vec.y = this->y * other.y;
			vec.z = this->z * other.z;
			return vec;
		}

		vector3 operator*( const float& other ) const
		{
			vector3 vec;
			vec.x = this->x * other;
			vec.y = this->y * other;
			vec.z = this->z * other;
			return vec;
		}

		inline float GetMagnitude( ) const
		{
			return sqrt( x * x + y * y + z * z );
		}

		inline float GetDistance( const vector3& other ) const
		{
			return (*this - other).GetMagnitude( );
		}
	};
	static_assert(sizeof( rage::vector3 ) == 0x10);

	class vector4
	{
	public:
		float x, y, z, w;

		constexpr vector4( float x, float y, float z, float w ) :
			x( x ),
			y( y ),
			z( z ),
			w( w )
		{
		}

		constexpr vector4( ) :
			x( ),
			y( ),
			z( ),
			w( )
		{
		}
	};

	union matrix34 {
		float data[4][4];
		struct
		{
			struct
			{
				float x, y, z, w;
			} rows[3];
		};
	};

	union matrix44 {
		float data[4][4];
		struct
		{
			struct
			{
				float x, y, z, w;
			} rows[4];
		};
	};


	using fvector2 = ImVec2;
}
#pragma pack(pop)

enum eAnimBoneTag : int
{
	BONETAG_NULL = -1,

	BONETAG_ROOT = 0,
	BONETAG_PELVIS = 11816,
	BONETAG_SPINE = 23553,
	BONETAG_SPINE1 = 24816,
	BONETAG_SPINE2 = 24817,
	BONETAG_SPINE3 = 24818,
	BONETAG_NECK = 39317,
	BONETAG_HEAD = 31086,
	BONETAG_R_CLAVICLE = 10706,
	BONETAG_R_UPPERARM = 40269,
	BONETAG_R_FOREARM = 28252,
	BONETAG_R_HAND = 57005,
	BONETAG_R_FINGER0 = 58866,
	BONETAG_R_FINGER01 = 64016,
	BONETAG_R_FINGER02 = 64017,
	BONETAG_R_FINGER1 = 58867,
	BONETAG_R_FINGER11 = 64096,
	BONETAG_R_FINGER12 = 64097,
	BONETAG_R_FINGER2 = 58868,
	BONETAG_R_FINGER21 = 64112,
	BONETAG_R_FINGER22 = 64113,
	BONETAG_R_FINGER3 = 58869,
	BONETAG_R_FINGER31 = 64064,
	BONETAG_R_FINGER32 = 64065,
	BONETAG_R_FINGER4 = 58870,
	BONETAG_R_FINGER41 = 64080,
	BONETAG_R_FINGER42 = 64081,

	BONETAG_L_CLAVICLE = 64729,
	BONETAG_L_UPPERARM = 45509,
	BONETAG_L_FOREARM = 61163,
	BONETAG_L_HAND = 18905,
	BONETAG_L_FINGER0 = 26610,
	BONETAG_L_FINGER01 = 4089,
	BONETAG_L_FINGER02 = 4090,
	BONETAG_L_FINGER1 = 26611,
	BONETAG_L_FINGER11 = 4169,
	BONETAG_L_FINGER12 = 4170,
	BONETAG_L_FINGER2 = 26612,
	BONETAG_L_FINGER21 = 4185,
	BONETAG_L_FINGER22 = 4186,
	BONETAG_L_FINGER3 = 26613,
	BONETAG_L_FINGER31 = 4137,
	BONETAG_L_FINGER32 = 4138,
	BONETAG_L_FINGER4 = 26614,
	BONETAG_L_FINGER41 = 4153,
	BONETAG_L_FINGER42 = 4154,

	BONETAG_L_THIGH = 58271,
	BONETAG_L_CALF = 63931,
	BONETAG_L_FOOT = 14201,
	BONETAG_L_TOE = 2108,
	BONETAG_R_THIGH = 51826,
	BONETAG_R_CALF = 36864,
	BONETAG_R_FOOT = 52301,
	BONETAG_R_TOE = 20781,

	BONETAG_PH_L_HAND = 60309,
	BONETAG_PH_R_HAND = 28422,

	MH_R_Elbow = 0xBB0,
	MH_L_Elbow = 0x58B7,
};

class Engine : public Singleton<Engine>
{
public:

	// Game related

	rage::fvector2 ViewMatrix( rage::vector3 pos );
	rage::vector3 BonePosition( uintptr_t entity, int boneIndex );
	rage::fvector2 BoneViewMatrix( uintptr_t entity, int boneIndex );

	// Utils

	bool SetGameMouseFocus( bool focus );
	bool on_screen( rage::fvector2 pos );
};

inline Engine& _Engine = Engine::Get( );