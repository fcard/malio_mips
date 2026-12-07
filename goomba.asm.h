.text
goomba.interaction:
  addi $sp, $sp, -24
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)
  sw $s4, 20($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $a2
  move $s3, $a3
  move $s4, $v0

  la $a0, sprite.bin.Sprites.Enemies.Goomba1
  li $a1, 3
  move $a2, $s0
  move $a3, $s1
  jal graphics.clear_image

  lw $t0, mario.x
  lw $t1, mario.y
  addi $t1, $t1, 16
  sub $t0, $s0, $t0
  sub $t1, $s1, $t1
  mul $t0, $t0, $t0
  mul $t1, $t1, $t1
  add $t0, $t0, $t1
  bge $t0, 256, goomba.no_mario
  lw $t0, mario.invulnerability
  blt $zero, $t0, goomba.no_mario

  lw $t0, mario.speed_y
  beq $zero, $t0, goomba.deal_damage 

  lw $t0, mario.y
  addi $t0, $t0, 16
  bge $t0, $s1, goomba.deal_damage 

  li $t0, -24
  sw $t0, mario.speed_y

  li $t0, 1
  sw $t0, return_to_loop_start

  la $t0, goomba.interaction.destroy
  sw $t0, 0($s4)
  li $t0, 32
  sw $t0, 12($s4)
  j goomba.show

goomba.deal_damage:
  lw $t0, mario.big
  bne $t0, $zero, goomba.deal_damage.big

  li $t0, 200
  sw $t0, mario.death_frame

  sw $zero, mario.speed_x
  sw $zero, mario.speed_y

  li $t0, 1
  sw $t0, return_to_loop_start
  j goomba.show

goomba.deal_damage.big:
  li $t0, 66
  sw $t0, mario.shrink_frame

  li $t0, 300
  sw $t0, mario.invulnerability

  li $t0, 1
  sw $t0, return_to_loop_start

  neg $s3, $s3
  sw $s3, 16($s4) 

goomba.no_mario:
  add $t0, $s0, $s3
  blt $t0, $zero, goomba.screen_left_extreme
  bge $t0, 240, goomba.screen_right_extreme
  j goomba.jumping_falling

goomba.screen_left_extreme:
goomba.screen_right_extreme:
  neg $s3, $s3
  sw $s3, 16($s4) 

goomba.jumping_falling:
  blt $s2, $zero, goomba.jumping_falling.yes
  sra $t1, $s0, 4
  sra $t2, $s1, 4
  addi $t2, $t2, 1
  sll $t2, $t2, 4
  la $t0, collision_boxes
  add $t0, $t0, $t1
  add $t0, $t0, $t2
  lb  $t0, 0($t0)
  beq $t0, $zero, goomba.jumping_falling.yes
  sra $t0, $t0, 1
  andi $t1, $s0, 15
  add $t1, $t1, $t0
  blt $t1, $zero, goomba.jumping_falling.yes
  bge $t1, 16, goomba.jumping_falling.yes
  j goomba.ground

goomba.jumping_falling.yes:
  bge $s2, 32, goomba.jumping_falling.no_speed_change
  addi $s2, $s2, 1
  sw $s2, 12($s4)
  lw $t0, frame_count
  andi $t0, $t0, 1
  bne $t0, $zero, goomba.jumping_falling.no_speed_change
  add $s0, $s0, $s3

goomba.jumping_falling.no_speed_change:
  sra $t0, $s2, 3
  add $s1, $s1, $t0
  sw $s1, 8($s4) 
  j goomba.show

goomba.ground:
  move $s2, $zero
  sw $s2, 12($s4)
  add $s0, $s0, $s3

goomba.show:
  lw $t0, frame_count
  andi $t0, $t0, 15
  la $a0, sprite.bin.Sprites.Enemies.Goomba1
  blt $t0, 8, goomba.show.no_change
  la $a0, sprite.bin.Sprites.Enemies.Goomba2
goomba.show.no_change:
  li $a1, 3
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  addi $a0, $s0, -2
  addi $a1, $s1, -4
  li $a2, 24
  li $a3, 20
  jal graphics.show_area

  sw $s0, 4($s4)

goomba.interaction.move.return:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  lw $s4, 20($sp)
  addi $sp, $sp, 24
  jr $ra

goomba.interaction.destroy:
  addi $sp, $sp, -20
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)

  move $s0, $v0
  move $s1, $a0
  move $s2, $a1
  move $s3, $a2

  la $a0, sprite.bin.Sprites.Enemies.Goomba3
  li $a1, 3
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  beq $s3, $zero, goomba.interaction.destroy.finish
  addi $s3, $s3, -1
  sw $s3, 12($s0)

  la $a0, sprite.bin.Sprites.Enemies.Goomba3
  li $a1, 3
  move $a2, $s1
  move $a3, $s2
  jal graphics.load_image
  j goomba.interaction.destroy.return

goomba.interaction.destroy.finish:
  move $a0, $s0
  jal interactions.remove

goomba.interaction.destroy.return:
  move $a0, $s1
  move $a1, $s2
  li $a2, 16
  li $a3, 16
  jal graphics.show_area

  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  addi $sp, $sp, 20
  jr $ra
  
  
