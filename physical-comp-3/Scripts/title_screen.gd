extends Node2D
var udp = PacketPeerUDP.new()
var listen_port = 4242
var turn_degrees = 10.0

func _ready() -> void:
	udp.bind(listen_port)
	
func _physics_process(_delta: float) -> void:
	while udp.get_available_packet_count() > 0:
		var packet = udp.get_packet()
		var data_str = packet.get_string_from_utf8().strip_edges()
		if data_str == "Forward":
			get_tree().change_scene_to_file("res://MainRace.tscn")

func _exit_tree() -> void:
	udp.close()
