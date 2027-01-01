#pragma once

#include <rayTracer.h>

#include <rObject.h>
#include <rObjectList.h>
#include <sphere.h>
#include <quad.h>
#include <camera.h>
#include <material.h>
#include <bvh.h>
#include <texture.h>

#include <stopwatch.h>

void bouncing_spheres_scene(rObjectList& objects);
void bouncing_spheres_scene_unoptimized(rObjectList& objects);
void bouncing_spheres_camera(Camera &cam);


void checkered_spheres_scene(rObjectList& objects);
void checkered_spheres_camera(Camera &cam);

void earth_scene(rObjectList& objects);
void earth_camera(Camera &cam);

void quads_scene(rObjectList& objects);
void quads_camera(Camera &cam);
