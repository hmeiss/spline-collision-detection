# Collision detection Endo & Colon

-struct SplineModel, see SplineHelper.h

-struct SplineCollDet with CollisionCheck(SplineModel endo, SplineModel colon) method, see AccelerationStructures.h

-CollisionResult member of SplineCollDet

- CollisionResult has 'std::vector<Eigen::Vector3f> linePoints':
	- linePoint[i] contact point on endo
	- linePoint[i+1] contact point on colon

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

mkdir buildfolder  
cmake -B buildfolder -S .  
make -C buildfolder && ./buildfolder/apps/Demo
