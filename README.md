# Collision detection between Endo & Colon

- struct `SplineModel`, see SplineHelper.h

- struct `SplineCollDet` with ```c++ CollisionCheck(SplineModel& endo, SplineModel& colon)``` method, see AccelerationStructures.h

- `CollisionResult` member of `SplineCollDet`

- `CollisionResult` has the member `std::vector<Eigen::Vector3f> linePoints` for contact information:
	- linePoint[i] contact point on endo
	- linePoint[i+1] contact point on colon


- This `CollisionResult` member can controll the accurancy/speed. Lower number -> faster:
    - `controlPointSegments` default 10
    - `controlRadiiSegments` default 10
    - How many points to interpolate between the SplineModel control Points and radius Points


# Usage
- Create SplineCollDet
- Fill or update SplineModel
- Call SplineCollDet.CollisionCheck(endo, colon)
- Lookup result in SplineCollDet.r.linePoints


# Dependencies
- Lib:
	- Eigen
- Demo:
	- Eigen
	- GLFW
	- OpenGL
	- GLEW
	- Threads 


# Build (lib + demo)

Inside project directory:

```sh
mkdir buildfolder  
cmake -B buildfolder -S . -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=[STATIC|SHARED]
make -C buildfolder && ./buildfolder/apps/Demo
```
