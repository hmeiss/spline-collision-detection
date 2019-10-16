//camera.cpp
#include "Camera.h"
#include <iostream>
using namespace std;

Camera::Camera() {
	camera_mode = FREE;
	camera_up = Eigen::Vector3f(0, 1, 0);
	field_of_view = 45;
	camera_position_delta = Eigen::Vector3f(0, 0, 0);
	camera_scale = .005f;
	max_pitch_rate = 5;
	max_heading_rate = 5;
	move_camera = false;
	zoom_camera = false;
	zoom = 1.0;
}
Camera::~Camera() {
}

void Camera::Reset() {
	camera_up = Eigen::Vector3f(0, 1, 0);
}

void Camera::Update() {
	//need to set the matrix state. this is only important because lighting doesn't work if this isn't done
	glViewport(viewport_x, viewport_y, window_width, window_height);

	if (camera_mode == ORTHO) {
		//our projection matrix will be an orthogonal one in this case
		//if the values are not floating point, this command does not work properly
		//need to multiply by aspect!!! (otherise will not scale properly)
		//projection = glm::ortho(-1.5f * float(aspect), 1.5f * float(aspect), -1.5f, 1.5f, -10.0f, 10.f);
	}
	else if (camera_mode == FREE) {
		camera_direction = (camera_look_at - camera_position ).normalized();
		projection = perspective<Eigen::Matrix4f::Scalar>(field_of_view, aspect, near_clip, far_clip);
		//detmine axis for pitch rotation
		Eigen::Vector3f axis = camera_direction.cross(camera_up);
		//compute quaternion for pitch based on the camera pitch angle
		Eigen::Quaternionf pitch_quat;
		pitch_quat = Eigen::AngleAxisf(camera_pitch, axis);
		//determine heading quaternion from the camera up vector and the heading angle
		Eigen::Quaternionf heading_quat;
		heading_quat = Eigen::AngleAxisf(camera_heading, camera_up);
		//add the two quaternions
		Eigen::Quaternionf temp = pitch_quat * heading_quat;
		temp = temp.normalized();
		//update the direction from the quaternion
		//camera_direction = glm::rotate(temp, camera_direction);
		Eigen::Matrix3f R = temp.toRotationMatrix();
		camera_direction = R * camera_direction; 
		//add the camera delta
		//Eigen::Matrix3f R = temp.toRotationMatrix();
		//camera_position = R * camera_position;// += camera_position_delta;
		camera_position += camera_position_delta;
		//set the look at to be infront of the camera
		camera_look_at = camera_position + camera_direction * 1.0f;
		
		////damping for smooth camera
		camera_heading *= .5;
		camera_pitch *= .5;
		camera_position_delta = camera_position_delta * .8f;
	}
	else if (camera_mode == SPHERE) {

		camera_direction = (camera_look_at - camera_position ).normalized();
		projection = perspective<Eigen::Matrix4f::Scalar>(field_of_view, aspect, near_clip, far_clip);
		//detmine axis for pitch rotation
		Eigen::Vector3f axis = camera_direction.cross(camera_up);
		//compute quaternion for pitch based on the camera pitch angle
		Eigen::Quaternionf pitch_quat;
		pitch_quat = Eigen::AngleAxisf(camera_pitch, axis);
		//determine heading quaternion from the camera up vector and the heading angle
		Eigen::Quaternionf heading_quat;
		heading_quat = Eigen::AngleAxisf(camera_heading, camera_up);
		//add the two quaternions
		Eigen::Quaternionf temp = pitch_quat * heading_quat;
		temp = temp.normalized();
		//update the direction from the quaternion
		//camera_direction = glm::rotate(temp, camera_direction);
		//add the camera delta
		Eigen::Matrix3f R = temp.toRotationMatrix();
		camera_position = R * camera_position;// += camera_position_delta;
		//set the look at to be infront of the camera
		//camera_look_at = camera_position + camera_direction * 1.0f;

		//damping for smooth camera
		camera_heading *= .005;
		camera_pitch *= .005;
		camera_position_delta = camera_position_delta * .008f;
	}

	//compute the MVP
	view = lookAt<Eigen::Matrix4f::Scalar>(camera_position*zoom, camera_look_at, camera_up);
	//model = Eigen::Matrix4f();
	MVP = projection * view; //* model;
}

//Setting Functions
void Camera::SetMode(CameraType cam_mode) {
	camera_mode = cam_mode;
	camera_up = Eigen::Vector3f(0, 1, 0);
}

void Camera::SetPosition(Eigen::Vector3f pos) {
	camera_position = pos;
}

void Camera::SetLookAt(Eigen::Vector3f pos) {
	camera_look_at = pos;
}
void Camera::SetFOV(double fov) {
	field_of_view = fov;
}
void Camera::SetViewport(int loc_x, int loc_y, int width, int height) {
	viewport_x = loc_x;
	viewport_y = loc_y;
	window_width = width;
	window_height = height;
	//need to use doubles division here, it will not work otherwise and it is possible to get a zero aspect ratio with integer rounding
	aspect = double(width) / double(height);
	;
}
void Camera::SetClipping(double near_clip_distance, double far_clip_distance) {
	near_clip = near_clip_distance;
	far_clip = far_clip_distance;
}

void Camera::Move(CameraDirection dir) {
	if (camera_mode == FREE) {
		switch (dir) {
		case UP:
			camera_position_delta += camera_up * camera_scale;
			break;
		case DOWN:
			camera_position_delta -= camera_up * camera_scale;
			break;
		case LEFT:
			camera_position_delta -= camera_direction.cross(camera_up) * camera_scale;
			break;
		case RIGHT:
			camera_position_delta += camera_direction.cross(camera_up) * camera_scale;
			break;
		case FORWARD:
			camera_position_delta += camera_direction * camera_scale;
			break;
		case BACK:
			camera_position_delta -= camera_direction * camera_scale;
			break;
		}
	}
}
void Camera::ChangePitch(float degrees) {
	//Check bounds with the max pitch rate so that we aren't moving too fast
	if (degrees < -max_pitch_rate) {
		degrees = -max_pitch_rate;
	}
	else if (degrees > max_pitch_rate) {
		degrees = max_pitch_rate;
	}
	camera_pitch += degrees;

	//Check bounds for the camera pitch
	if (camera_pitch > 360.0f) {
		camera_pitch -= 360.0f;
	}
	else if (camera_pitch < -360.0f) {
		camera_pitch += 360.0f;
	}
}
void Camera::ChangeHeading(float degrees) {
	//Check bounds with the max heading rate so that we aren't moving too fast
	if (degrees < -max_heading_rate) {
		degrees = -max_heading_rate;
	}
	else if (degrees > max_heading_rate) {
		degrees = max_heading_rate;
	}
	//This controls how the heading is changed if the camera is pointed straight up or down
	//The heading delta direction changes
	//if (camera_pitch > 90 && camera_pitch < 270 || (camera_pitch < -90 && camera_pitch > -270)) {
	//	camera_heading -= degrees;
	//}
	//else {
		camera_heading += degrees;
	//}
	//Check bounds for the camera heading
	if (camera_heading > 360.0f) {
		camera_heading -= 360.0f;
	}
	else if (camera_heading < -360.0f) {
		camera_heading += 360.0f;
	}
}
void Camera::Move2D(int x, int y) {
	//compute the mouse delta from the previous mouse position
	Eigen::Vector3f mouse_delta = mouse_position - Eigen::Vector3f(x, y, 0);
	//if the camera is moving, meaning that the mouse was clicked and dragged, change the pitch and heading
	if (move_camera) {
		ChangeHeading(0.001f * mouse_delta.x());
		ChangePitch(0.001f * mouse_delta.y());
	}
	else if (zoom_camera)
	{
		zoom += mouse_delta.x() * 0.005;
	}
	mouse_position = Eigen::Vector3f(x, y, 0);
}

void Camera::SetPos(int button, int state, int x, int y) {
	if (button == GLFW_MOUSE_BUTTON_RIGHT && state == GLFW_PRESS)
	{
		zoom_camera = true;
	}
	else if (button == GLFW_MOUSE_BUTTON_RIGHT && state == GLFW_RELEASE)
	{
		zoom_camera = false;
	}
	//else if (button == 3 && state == GLUT_DOWN) {
	//	camera_position_delta += camera_up * .005f;
	//}
	//else if (button == 4 && state == GLUT_DOWN) {
	//	camera_position_delta -= camera_up * .005f;
	//}
	else if (button == GLFW_MOUSE_BUTTON_LEFT && state == GLFW_PRESS) {
		move_camera = true;
	}
	else if (button == GLFW_MOUSE_BUTTON_LEFT && state == GLFW_RELEASE) {
		move_camera = false;
	}
	mouse_position = Eigen::Vector3f(x, y, 0);
}

CameraType Camera::GetMode() {
	return camera_mode;
}

void Camera::GetViewport(int &loc_x, int &loc_y, int &width, int &height) {
	loc_x = viewport_x;
	loc_y = viewport_y;
	width = window_width;
	height = window_height;
}

void Camera::GetMatricies(Eigen::Matrix4f &P, Eigen::Matrix4f &V, Eigen::Matrix4f &M) {
	P = projection;
	V = view;
	M = model;
}









































#if 0

#include "camera.h"
#include "gl_globals.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/quaternion.hpp>

//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
Camera::Camera()
{
  _pos = glm::vec4(1.f, 1.f, 1.f, 1.f);
  _target = Eigen::Vector3f(0.f, 0.f, 0.f);
  _up = Eigen::Vector3f(0.f, 0.f, 1.f);
  _modelview = Eigen::Matrix4f(1.0f);
  _projection = Eigen::Matrix4f(1.0f);


  _oldX = 0;
  _oldY = 0;
  _theta = 0.0;
  _phi = 0.0;
  _radius = 1.0;

  _speed = 0.001;
}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
Camera::~Camera()
{

}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::setupCamera(float pos_x,
                         float pos_y,
                         float pos_z,
                         float pos_w,
                         float view_x,
                         float view_y,
                         float view_z,
                         float up_x,
                         float up_y,
                         float up_z)
{
  _pos = glm::vec4(pos_x, pos_y, pos_z, pos_w); // set position
  _target = Eigen::Vector3f(view_x, view_y, view_z); // set view
  _up = Eigen::Vector3f(up_x, up_y, up_z); // set the up vector

  Eigen::Vector3f res = Eigen::Vector3f(_pos) - Eigen::Vector3f(_target);
  _radius = glm::length(res);

}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::moveCamera(float speed)
{
  Eigen::Vector3f vVector = _target - Eigen::Vector3f(_pos); // Get the view vector

  // forward positive camera speed and backward negative camera speed.
  _pos.x = _pos.x + vVector.x * speed;
  _pos.y = _pos.y + vVector.y * speed;
  //_target.x = _target.x + vVector.x * speed;
  //_target.y = _target.y + vVector.y * speed;
}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::distCamera(float speed)
{
  Eigen::Vector3f vVector = _target - Eigen::Vector3f(_pos); // Get the view vector
  Eigen::Vector3f pos = Eigen::Vector3f(_pos) + speed * vVector;

  if (glm::dot(_target - pos, vVector) > 0.01f)
  {
    // forward positive camera speed and backward negative camera speed.
    _pos = glm::vec4(pos, _pos.w);
  }
}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::rotate(float speed)
{
  Eigen::Vector3f vVector = _target - Eigen::Vector3f(_pos); // Get the view vector

  _target.y =
      (float) (_pos.y + sin(speed) * vVector.x + cos(speed) * vVector.y);
  _target.x =
      (float) (_pos.x + cos(speed) * vVector.x - sin(speed) * vVector.y);
}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::rotatePosition(float speed)
{
  Eigen::Vector3f vVector = Eigen::Vector3f(_pos) - _target;

  _pos.y =
      (float) (_target.y + sin(speed) * vVector.x + cos(speed) * vVector.y);
  _pos.x =
      (float) (_target.x + cos(speed) * vVector.x - sin(speed) * vVector.y);
}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::strafeCamera(float speed)
{
  Eigen::Vector3f vVector = _target - Eigen::Vector3f(_pos); // Get the view vector
  Eigen::Vector3f vOrthoVector; // Orthogonal vector for the view vector

  //vOrthoVector.x = -vVector.y;
  //vOrthoVector.y = vVector.x;

  vOrthoVector.x = 1.0;// vVector.x;
  vOrthoVector.y = 1.0;//vVector.y;

  // left positive cameraspeed and right negative -cameraspeed.
  _pos.x = _pos.x + vOrthoVector.x * speed;
  _pos.y = _pos.y + vOrthoVector.y * speed;
  //_target.x = _target.x + vOrthoVector.x * speed;
  //_target.y = _target.y + vOrthoVector.y * speed;
}
//-----------------------------------------------------------------------------
// 
//-----------------------------------------------------------------------------
void Camera::apply()
{
  /*gluLookAt(_pos.x,  _pos.y,  _pos.z,	
   _target.x, _target.y, _target.z,
   _up.x,   _up.y,   _up.z);*/
  _modelview = Eigen::Matrix4f(1.0f);
  _modelview *= glm::lookAt(Eigen::Vector3f(_pos), _target, _up);
  _mvpmatrix = _projection * _modelview;
}
//-----------------------------------------------------------------------------
// applyProjection
//-----------------------------------------------------------------------------
void Camera::applyProjection(float fov, int w, int h, float zNear, float zFar)
{
  /*glMatrixMode(GL_PROJECTION); //Select The Projection Matrix
   glLoadIdentity(); //Reset The Projection Matrix
   gluPerspective(fov,(GLfloat) w/ (GLfloat) h, zNear, zFar);
   glMatrixMode(GL_MODELVIEW);*/
  _projection = Eigen::Matrix4f(1.0f);
  _projection *= glm::perspective(fov, (GLfloat) w / h, zNear, zFar);
  _mvpmatrix = _projection * _modelview;
}
//-----------------------------------------------------------------------------
// applyProjection
//-----------------------------------------------------------------------------
void Camera::applyProjection(float fov, float aspect, float zNear, float zFar)
{
  /*glMatrixMode(GL_PROJECTION); //Select The Projection Matrix
   glLoadIdentity(); //Reset The Projection Matrix
   gluPerspective(fov, aspect, zNear, zFar);
   glMatrixMode(GL_MODELVIEW);*/
  _projection = Eigen::Matrix4f(1.0f);
  _projection *= glm::perspective(fov, aspect, zNear, zFar);
  _mvpmatrix = _projection * _modelview;
}
//-----------------------------------------------------------------------------
// http://www.lighthouse3d.com/tutorials/glsl-tutorial/the-normal-matrix/
//-----------------------------------------------------------------------------
void Camera::computeNormalMatrix(glm::mat3* mat)
{
  glm::mat3 submv = glm::mat3(_modelview);
  submv = glm::inverse(submv);
  *mat = glm::transpose(submv);
}


//trackball Control
/**
* Convert the mouse cursor coordinate on the window (i.e. from (0,0) to (windowWidth, windowHeight))
* into normalized screen coordinate (i.e. (-1, -1) to (1, 1)
*/
Eigen::Vector3f Arcball::toScreenCoord(double x, double y) {
	Eigen::Vector3f coord(0.0f);

	if (xAxis)
		coord.x = (2 * x - _windowWidth) / _windowWidth;

	if (yAxis)
		coord.y = -(2 * y - _windowHeight) / _windowHeight;

	/* Clamp it to border of the windows, comment these codes to allow rotation when cursor is not over window */
	coord.x = glm::clamp(coord.x, -1.0f, 1.0f);
	coord.y = glm::clamp(coord.y, -1.0f, 1.0f);

	float length_squared = coord.x * coord.x + coord.y * coord.y;
	if (length_squared <= 1.0)
		coord.z = sqrt(1.0 - length_squared);
	else
		coord = glm::normalize(coord);

	return coord;
}






void Camera::startMoving(int x, int y)
{
	_oldX = x;
	_oldY = y;
}


void Camera::moveCamera(int x, int y)
{
	//you might need to adjust this multiplier(0.01)
	


	/* Tracking the subsequent */
	currPos = toScreenCoord(x, y);

	/* Calculate the angle in radians, and clamp it between 0 and 90 degrees */
	angle = acos(std::min(1.0f, glm::dot(prevPos, currPos)));

	/* Cross product to get the rotation axis, but it's still in camera coordinate */
	camAxis = glm::cross(prevPos, currPos);

	
	/*_theta += (x - _oldX)*_speed;
	_phi += (y - _oldY)*_speed;

	Eigen::Vector3f v(0.0, 0.0, -_radius);

	glm::quat q1 = glm::angleAxis(_phi, Eigen::Vector3f(1.0, 0.0, 0.0));
	glm::quat q2 = glm::angleAxis(_theta, Eigen::Vector3f(0.0, 1.0, 0.0));

	Eigen::Vector3f ret = glm::rotate(q1, v);
	v = glm::rotate(q2, ret);

	_pos.x = _target.x + v.x;
	_pos.y = _target.y + v.y;
	_pos.z = _target.z + v.z;

	_oldX = x;
	_oldY = y;*/
}


void Camera::zoom( int x, int y )
{
	_radius += (x - _oldX) * -_speed;

	//_pos.x = _target.x + _radius*cos(_phi)*sin(_theta);
	//_pos.y = _target.y + _radius*sin(_phi)*sin(_theta);
	//_pos.z = _target.z - _radius*cos(_theta);


	Eigen::Vector3f v(0.0, 0.0, -_radius);

	glm::quat q1 = glm::angleAxis(_phi, Eigen::Vector3f(1.0, 0.0, 0.0));
	glm::quat q2 = glm::angleAxis(_theta, Eigen::Vector3f(0.0, 1.0, 0.0));

	Eigen::Vector3f ret = glm::rotate(q1, v);
	v = glm::rotate(q2, ret);

	_pos.x = _target.x + v.x;
	_pos.y = _target.y + v.y;
	_pos.z = _target.z + v.z;

	_oldX = x;
	_oldY = y;
}


void Camera::rotateX()
{
	_theta += _speed;

	Eigen::Vector3f v(0.0, 0.0,-_radius);
	//Eigen::Vector3f ret = glm::rotateY(v, _theta);
	//v = glm::rotateX(ret, _phi);

	glm::quat q1 = glm::angleAxis(_phi, Eigen::Vector3f(1.0, 0.0, 0.0));
	glm::quat q2 = glm::angleAxis(_theta, Eigen::Vector3f(0.0, 1.0, 0.0));

	Eigen::Vector3f ret = glm::rotate(q1, v);
	v = glm::rotate(q2, ret);


	//_pos.x = _target.x + _radius*cos(_phi)*sin(_theta);
	//_pos.y = _target.y + _radius*sin(_phi)*sin(_theta);
	//_pos.z = _target.z - _radius*cos(_theta);

	_pos.x = _target.x + v.x;
	_pos.y = _target.y + v.y;
	_pos.z = _target.z + v.z;

	printf("Pos: %d %d %d\n", _pos.x, _pos.y, _pos.z);

}


void Camera::rotateY()
{
	_phi += _speed;


	Eigen::Vector3f v(0.0, 0.0, -_radius);

	glm::quat q1 = glm::angleAxis(_phi, Eigen::Vector3f(1.0, 0.0, 0.0));
	glm::quat q2 = glm::angleAxis(_theta, Eigen::Vector3f(0.0, 1.0, 0.0));

	Eigen::Vector3f ret = glm::rotate(q1, v);
	v = glm::rotate(q2, ret);

	_pos.x = _target.x + v.x;
	_pos.y = _target.y + v.y;
	_pos.z = _target.z + v.z;

	printf("Pos: %d %d %d\n", _pos.x, _pos.y, _pos.z);
}
#endif
