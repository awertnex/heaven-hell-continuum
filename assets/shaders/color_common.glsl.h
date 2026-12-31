float fade_quintic(float t)
{
	return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

vec3 fade_quintic(vec3 t)
{
	return t * t * t * (t * (t * 6.0 - 15.0) + 10.0);
}

vec3 color_enrich(vec3 src, float richness)
{
	return mix(src, fade_quintic(src), richness);
}

vec3 saturation_get(vec3 src, float saturation)
{
	vec3 monochrome = vec3((src.r + src.g + src.b) / 3.0);
	return mix(monochrome, src, saturation);
}

vec3 reinhard_tone_mapping(vec3 color, float white_point)
{
	white_point *= white_point;
	color = (color * (1.0 + color / white_point)) / (1.0 + color);
	return color * color;
}
