# Collision detection between Endo & Colon

-struct `SplineModel`, see SplineHelper.h

-struct `SplineCollDet` with ```c++ CollisionCheck(SplineModel& endo, SplineModel& colon)``` method, see AccelerationStructures.h

-`CollisionResult` member of `SplineCollDet`

- `CollisionResult` has member `std::vector<Eigen::Vector3f> linePoints`:
	- linePoint[i] contact point on endo
	- linePoint[i+1] contact point on colon


# Usage
- Fill SplineModel
- Create SplineCollDet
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

```sh
mkdir buildfolder  
cmake -B buildfolder -S . -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=[STATIC|SHARED]
make -C buildfolder && ./buildfolder/apps/Demo
```
