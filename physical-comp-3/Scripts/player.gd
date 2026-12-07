extends CharacterBody3D
var SPEED = 10.0
var target_velocity = Vector3.ZERO
var udp = PacketPeerUDP.new()
var listen_port = 4242
var turn_amount = 10.0
var moving = false

func _ready() -> void:
	udp.bind(listen_port)
	
func _physics_process(_delta: float) -> void:
	$Camera3D/RichTextLabel.text="Laps: {laps} / 3".format({"laps": MainGame.lapsCompleted})
	while udp.get_available_packet_count() > 0:
		var packet = udp.get_packet()
		var data_str = packet.get_string_from_utf8().strip_edges()
		if data_str == "L":
			rotate_y(deg_to_rad(turn_amount))
			print("balls")
		elif data_str == "R":
			rotate_y(deg_to_rad(-turn_amount))
			print("balls")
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
