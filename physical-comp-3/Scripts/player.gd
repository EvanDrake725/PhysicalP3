extends CharacterBody3D
var SPEED = 5.0
var target_velocity = Vector3.ZERO
var udp = PacketPeerUDP.new()
var listen_port = 4242
var turn_degrees = 10.0
var moving = false

func _ready() -> void:
	var err = udp.bind(listen_port)
	if err != OK:
		print("Error binding to port: ", err)
	else:
		print("Listening for Arduino on UDP port ", listen_port)

func _physics_process(_delta: float) -> void:
	while udp.get_available_packet_count() > 0:
		var packet = udp.get_packet()
		var data_str = packet.get_string_from_utf8().strip_edges()
		if data_str == "L":
			rotate_y(deg_to_rad(turn_degrees))
		elif data_str == "R":
			rotate_y(deg_to_rad(-turn_degrees))
		elif data_str == "Forward":
			moving= true
		elif data_str == "Stop":
			moving= false
		if moving:
			var direction = -transform.basis.z.normalized()
			velocity.x = direction.x * SPEED
			velocity.z = direction.z * SPEED
		else:
			velocity.x = move_toward(velocity.x, 0, SPEED)
			velocity.z = move_toward(velocity.z, 0, SPEED)
	move_and_slide()

func _exit_tree() -> void:
	udp.close()
