#pragma once

#include "Includes.h"

class Functions : public Singleton<Functions> {

private:

public:

	void cped_loop( );
	void object_loop( );
	void vehicle_loop( );

};

inline Functions& _Functions = Functions::Get( );