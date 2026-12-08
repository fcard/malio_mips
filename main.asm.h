#define KEYBOARD_ADDR 0xffff0004
#define KEYBOARD_READY_BIT 0xffff0000

.data
static_data:
  .space 262144

.text
_start:
  jal main
  li $v0, 10
  syscall

#include "graphics.asm.h"
#include "interactions.asm.h"
#include "brick.asm.h"
#include "question_block.asm.h"
#include "mushroom.asm.h"
#include "fire_flower.asm.h"
#include "fireball.asm.h"
#include "coin.asm.h"
#include "coin_ui.asm.h"
#include "goomba.asm.h"

.text
main:
  add $sp, $sp, -4
  sw $ra, 0($sp)
  la $a0, sprite.bin.Sprites.sky_bg
  li $a1, 0
  li $a2, 0
  li $a3, 0
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  li $a2, 120
  li $a3, 192
  jal graphics.load_image

  li $s0, 0
  li $s1, 224
  li $s2, 256
  li $s3, 1
  la $s4, collision_boxes
main.ground_loop:
  la $a0, sprite.bin.Sprites.ground
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  sra $t0, $s0, 4
  add $t0, $t0, $s1
  add $t0, $t0, $s4
  sb $s3, 0($t0)

  addi $s0, $s0, 16
  bne $s0, $s2, main.ground_loop
  move $s0, $zero
  addi $s1, $s1, 16
  bne $s1, $s2, main.ground_loop

  li $s0, 88
  li $s1, 112
  li $s2, 208
  li $s3, 1
  li $s5, 168
  la $s6, bricks
main.brick_loop:
  la $a0, sprite.bin.Sprites.brick
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  sra $t0, $s0, 4
  add $t0, $t0, $s1
  add $t0, $t0, $s4
  sb $s3, 0($t0)

  sra $t0, $s0, 3
  sll $t1, $s1, 1
  add $t0, $t0, $t1
  add $t0, $t0, $s6
  li $t1, 1
  li $t2, 2
  sb $t1, 0($t0)
  sb $t2, 1($t0)

  addi $s0, $s0, 16
  bne $s0, $s5, main.brick_loop
  li $s0, 56
  addi $s5, $s5, 32
  addi $s1, $s1, 48
  bne $s1, $s2, main.brick_loop

  li $s3, -16
  sb $s3, 117($s4)
  sb $s3, 163($s4)
  li $s3, 16
  sb $s3, 122($s4)
  sb $s3, 172($s4)

  li $t1, 3
  li $t2, 4
  sb $t1, 239($s6)
  sb $t2, 240($s6)

  li $t1, 7
  li $t2, 8
  sb $t1, 331($s6)
  sb $t2, 332($s6)
  sb $t1, 339($s6)
  sb $t2, 340($s6)

  li $t1, 9
  li $t2, 10
  sb $t1, 335($s6)
  sb $t2, 336($s6)

  la $v0, goomba.interaction
  li $a0, 120
  li $a1, 144
  li $a2, 0
  li $a3, 1
  jal interactions.add

  la $v0, question_block.interaction
  li $a0, 120
  li $a1, 112
  li $a2, 0
  addi $a3, $s6, 239
  jal interactions.add

  la $v0, coin.interaction.animate
  li $a0, 88
  li $a1, 136
  li $a2, 0
  jal interactions.add

  la $v0, coin.interaction.animate
  li $a0, 120
  li $a1, 136
  li $a2, 0
  jal interactions.add

  la $v0, coin.interaction.animate
  li $a0, 152
  li $a1, 136
  li $a2, 0
  jal interactions.add
  
  la $v0, coin_ui.interaction
  li $a0, 24
  li $a1, 24
  jal interactions.add

  la $a0, sprite.bin.Sprites.Enemies.Goomba1
  li $a1, 3
  li $a2, 120
  li $a3, 144
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.question_block
  li $a1, 1
  li $a2, 120
  li $a3, 112
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.BG.Bush
  li $a1, 1
  li $a2, 16
  li $a3, 208
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.BG.SmallBush
  li $a1, 1
  li $a2, 112
  li $a3, 208
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.BG.Mountain
  li $a1, 1
  li $a2, 164
  li $a3, 175
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.BG.Cloud
  li $a1, 1
  li $a2, 48
  li $a3, 48
  jal graphics.load_image

  la $a0, sprite.bin.Sprites.BG.Cloud
  li $a1, 1
  li $a2, 172
  li $a3, 80
  jal graphics.load_image

  jal graphics.show

  li $v0, 30
  syscall
  move $s6, $a0

main.loop:
  li $v0, 30
  syscall
  sub $t0, $a0, $s6
  bge $t0, $zero, main.loop.frame_update
  move $s6, $a0
  move $t0, $zero
  j main.loop.frame_advanced

main.loop.frame_update:
  bge $t0, 17, main.loop.frame_advanced
  li $a0, 17
  sub $a0, $a0, $t0
  li $v0, 32
  syscall

main.loop.frame_advanced:
  move $s6, $a0
  lw $t0, KEYBOARD_READY_BIT
  sw $t0, keyboard.ready_bit
  beq $t0, $zero, main.loop.keyboard_not_ready
  lw $t0, KEYBOARD_ADDR
  sw $t0, keyboard.last_input
main.loop.keyboard_not_ready:

  lw $t0, mario.death_frame
  beq $t0, $zero, main.loop.check_invulnerability

  addi $t0, $t0, -1
  sw $t0, mario.death_frame
  blt $zero, $t0, main.loop.death
  li $v0, 10
  syscall

main.loop.death:
  lw $s1, mario.x
  lw $s2, mario.y
  lw $s3, mario.speed_y
  bge $s2, 256, main.loop.death.no_show
  bge $t0, 300, main.loop.death.no_speed_change
  bge $s3, 24, main.loop.death.no_speed_change
  addi $s3, $s3, 1
  sw $s3, mario.speed_y

main.loop.death.no_speed_change:
  sra $s3, $s3, 3
  la $a0, sprite.bin.Sprites.Mario.Dead
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  add $s2, $s2, $s3
  la $a0, sprite.bin.Sprites.Mario.Dead
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.load_image

  move $a0, $s1
  sub $a1, $s2, $s3
  li $a2, 36
  li $a3, 16
  jal graphics.show_area

  sw $s2, mario.y
  j main.loop

main.loop.death.no_show:
  la $a0, sprite.bin.Sprites.Mario.Dead
  li $a1, 2
  move $a2, $s1
  li $a3, 220
  jal graphics.clear_image

  move $a0, $s1
  li $a1, 220
  li $a2, 35
  li $a3, 16
  jal graphics.show_area

  j main.loop

main.loop.check_invulnerability:
  lw $t0, mario.invulnerability
  beq $t0, $zero, main.loop.check_shrinking
  addi $t0, $t0, -1
  sw $t0, mario.invulnerability

  lw $a0, mario.last_sprite
  andi $a0, $a0, 0xfffffffe
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.clear_image

  lw $a0, mario.last_sprite
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.mario.load_image

  lw $a0, mario.x
  lw $a1, mario.y
  li $a2, 32
  li $a3, 16
  jal graphics.show_area

main.loop.check_shrinking:
  lw $t0, mario.shrink_frame
  beq $t0, $zero, main.loop.check_growth
  addi $t1, $t0, -1
  sw $t1, mario.shrink_frame
  blt $zero, $t1, main.shrink

  sw $zero, mario.animation
  sw $zero, mario.big
  sw $zero, mario.fire_flower
  sw $zero, mario.animation.stand
  sw $zero, mario.fire_throw_frame
  li $t1, 1
  sw $t1, mario.animation.run
  li $t1, 4
  sw $t1, mario.animation.jump
  la $t1, sprite.bin.Sprites.Mario.Standing
  sw $t1, mario.sprite.stand
  la $t1, sprite.bin.Sprites.Mario.Jump
  sw $t1, mario.sprite.jump
  j main.loop

main.loop.check_growth:
  lw $t0, mario.big
  bne $t0, $zero, main.loop.check_fire
  lw $t0, mario.grow_frame
  beq $t0, $zero, main.loop.check_fire
  addi $t1, $t0, -1
  sw $t1, mario.grow_frame
  blt $zero, $t1, main.grow

  sw $zero, mario.animation
  li $t1, 1
  sw $t1, mario.big
  li $t1, 2
  sw $t1, mario.animation.stand
  li $t1, 3
  sw $t1, mario.animation.run
  li $t1, 5
  sw $t1, mario.animation.jump
  la $t1, sprite.bin.Sprites.Mario.StandingSuper
  sw $t1, mario.sprite.stand
  la $t1, sprite.bin.Sprites.Mario.JumpSuper
  sw $t1, mario.sprite.jump
  j main.loop

main.loop.check_fire:
  lw $t0, mario.grow_frame
  beq $t0, $zero, main.loop.check_fire_throw
  addi $t1, $t0, -1
  sw $t1, mario.grow_frame
  blt $zero, $t1, main.become_fire

  sw $zero, mario.animation
  li $t1, 1
  sw $t1, mario.fire_flower
  li $t1, 6
  sw $t1, mario.animation.stand
  li $t1, 7
  sw $t1, mario.animation.run
  li $t1, 8
  sw $t1, mario.animation.jump
  la $t1, sprite.bin.Sprites.Mario.StandingFire
  sw $t1, mario.sprite.stand
  la $t1, sprite.bin.Sprites.Mario.JumpFire
  sw $t1, mario.sprite.jump
  j main.loop

main.loop.check_fire_throw:
  lw $t0, mario.fire_flower
  beq $t0, $zero, main.loop.frame_count
  lw $t0, mario.fire_throw_frame
  beq $t0, $zero, main.loop.frame_count
  addi $t1, $t0, -1
  sw $t1, mario.fire_throw_frame
  blt $zero, $t1, main.loop.frame_count

  sw $zero, mario.animation
  li $t1, 1
  sw $t1, mario.fire_flower
  li $t1, 6
  sw $t1, mario.animation.stand
  li $t1, 7
  sw $t1, mario.animation.run
  li $t1, 8
  sw $t1, mario.animation.jump
  la $t1, sprite.bin.Sprites.Mario.StandingFire
  sw $t1, mario.sprite.stand
  la $t1, sprite.bin.Sprites.Mario.JumpFire
  sw $t1, mario.sprite.jump
  j main.loop

main.shrink:
  lw $s1, mario.x
  lw $s2, mario.y
  addi $s3, $t0, -1
  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  li $t1, 6
  div $s3, $t1
  mflo $t1
  sll $t1, $t1, 2
  la $t0, mario.shrink_animation
  add $t0, $t0, $t1
  lw $a0, 0($t0)
  lw $t0, mario.direction
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  move $a0, $s1
  move $a1, $s2
  li $a2, 32 
  li $a3, 16
  jal graphics.show_area
  j main.loop
  
main.grow:
  lw $s1, mario.x
  lw $s2, mario.y
  addi $s3, $t0, -1
  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  li $t1, 6
  div $s3, $t1
  mflo $t1
  sll $t1, $t1, 2
  la $t0, mario.grow_animation
  add $t0, $t0, $t1
  lw $a0, 0($t0)
  lw $t0, mario.direction
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  move $a0, $s1
  move $a1, $s2
  li $a2, 32 
  li $a3, 16
  jal graphics.show_area
  j main.loop

main.become_fire:
  lw $s1, mario.x
  lw $s2, mario.y
  addi $s3, $t0, -1
  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  li $t1, 6
  div $s3, $t1
  mflo $t1
  sll $t1, $t1, 2
  la $t0, mario.flash_animation
  add $t0, $t0, $t1
  lw $a0, 0($t0)
  lw $t0, mario.direction
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  move $a0, $s1
  move $a1, $s2
  li $a2, 32 
  li $a3, 16
  jal graphics.show_area
  j main.loop
  
main.loop.frame_count:
  lw $t0, frame_count
  addi $t0, $t0, 1
  sw $t0, frame_count

  la $s1, interactions
main.interactions:
  li $t1, 0x7fffffff
  sw $t1, interaction_last_removed
  lw $t1, 0($s1)
  beq $t1, $zero, main.post_interactions
  move $v0, $s1
  lw $a0, 4($s1)
  lw $a1, 8($s1)
  lw $a2, 12($s1)
  lw $a3, 16($s1)
  jalr $t1
  lw $t1, interaction_last_removed
  blt $t1, $s1, main.interactions
  addi $s1, $s1, 20
  j main.interactions
main.post_interactions:
  lw $t0, return_to_loop_start
  beq $t0, $zero, main.loop.continue
  sw $zero, return_to_loop_start
  j main.loop

main.loop.continue:
  lw $t0, mario.y
  lw $t1, mario.speed_y
  add $t0, $t0, $t1
  bge $t0, $zero, main.jumping_falling
  sw $zero, mario.speed_y

main.jumping_falling:
  lw $s3, mario.speed_y
  bne $s3, $zero, main.jumping_falling.yes
  lw $s1, mario.x
  lw $s2, mario.y
  addi $s1, $s1, 8
  sra $s1, $s1, 4
  sra $s2, $s2, 4
  addi $s2, $s2, 2
  sll $s2, $s2, 4
  la $t0, collision_boxes
  add $t0, $t0, $s1
  add $t0, $t0, $s2
  lb  $t0, 0($t0)
  bne $t0, $zero, main.ground
  
main.jumping_falling.yes:
  lw $t1, keyboard.ready_bit
  beq $t1, $zero, main.jumping_falling.continue
  lw $t0, keyboard.last_input
  bne $t0, 'j', main.jumping_falling.continue

  lw $t0, mario.fire_flower
  beq $t0, $zero, main.jumping_falling.continue
  lw $t0, fireball.count
  bge $t0, 2, main.jumping_falling.continue
  jal main.throw_fireball.func

main.jumping_falling.continue:
  lw $t1, mario.animation.jump
  sw $t1, mario.animation
  sw $zero, mario.animation_frame
  bge $s3, 40, main.jumping_falling.no_speed_change
  beq $s3, $zero, main.jumping_falling.speed_change
  lw $t0, frame_count
  li $t1, 3
  div $t0, $t1
  mfhi $t0
  beq $t0, 0, main.jumping_falling.no_speed_change
main.jumping_falling.speed_change:
  addi $s3, $s3, 1
  sw $s3, mario.speed_y
  bge $s3, 1, main.jumping_falling.no_speed_change
  lw $s5, mario.speed_x
  bge $s5, 4, main.jumping_falling.no_speed_change
  blt $s5, -3, main.jumping_falling.no_speed_change
  lw $t1, keyboard.ready_bit
  move $s0, $zero
  bne $t1, $zero, main.jumping_falling.air_control.without_input
  lw $t0, no_input_timer
  addi $s0, $t0, 1
  bge $s0, 3, main.jumping_falling.air_control.with_input
main.jumping_falling.air_control.without_input:
  lw $t0, keyboard.last_input
main.jumping_falling.air_control.with_input:
  beq $t0, 'd', main.jumping_falling.air_control.right
  beq $t0, 'a', main.jumping_falling.air_control.left
  beq $t0, 'D', main.jumping_falling.air_control.right
  beq $t0, 'A', main.jumping_falling.air_control.left
  j main.jumping_falling.no_speed_change
 
main.jumping_falling.air_control.right:
  addi $s5, $s5, 1
  sw $s5, mario.speed_x
  j main.jumping_falling.no_speed_change

main.jumping_falling.air_control.left:
  addi $s5, $s5, -1
  sw $s5, mario.speed_x

main.jumping_falling.no_speed_change:
  sw $s0, no_input_timer
  lw $s1, mario.x
  lw $s2, mario.y
  lw $s5, mario.speed_x
  move $s0, $s3
  sra $s3, $s3, 3
  beq $s5, 0, main.jumping_falling.go
  sra $s5, $s5, 2
  bne $s5, 0, main.jumping_falling.go
  li $s5, 1
main.jumping_falling.go:
  add $t0, $s1, $s5
  blt $t0, 0, main.jumping_falling.collision_check.left_screen_extreme
  bge $t0, 240, main.jumping_falling.collision_check.right_screen_extreme
  j main.jumping_falling.collision_check

main.jumping_falling.collision_check.left_screen_extreme:
  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  addi $a0, $s1, 16
  move $a1, $s2
  li $a2, 40
  li $a3, 8
  jal graphics.show_area

  move $t0, $zero
  move $s1, $zero
  move $s5, $zero
  j main.jumping_falling.collision_check

main.jumping_falling.collision_check.right_screen_extreme:
  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.clear_image

  addi $a0, $s1, -8
  move $a1, $s2
  li $a2, 40
  li $a3, 8
  jal graphics.show_area

  li $t0, 240
  li $s1, 240
  move $s5, $zero

main.jumping_falling.collision_check:
  blt $s3, $zero, main.jumping_falling.collision_check.up
  blt $zero, $s3, main.jumping_falling.collision_check.down
  j main.jumping_falling.collision_check.horizontal

main.jumping_falling.collision_check.up:
  add $t0, $s1, $s5
  addi $t0, $t0, 8
  add $t1, $s2, $s3
  sra $t0, $t0, 4
  sra $t1, $t1, 4
  sll $t1, $t1, 4
  la $t2, collision_boxes
  add $t2, $t2, $t0
  add $t2, $t2, $t1

  lw $t3, mario.big
  bne $t3, $zero, main.jumping_falling.collision_check.up.big
  addi $t2, $t2, 16

main.jumping_falling.collision_check.up.big:
  move $s4, $t2
  lb $t2, 0($t2)
  bne $t2, $zero, main.jumping_falling.collision_check.up.collided
  j main.jumping_falling.collision_check.horizontal

main.jumping_falling.collision_check.up.collided:
  andi $t0, $s2, 15
  slti $t0, $t0, 1
  move $s7, $s2
  sra $s2, $s2, 4
  sll $s2, $s2, 4

  add $a0, $s1, $s5
  addi $a0, $a0, 8
  sra $a0, $a0, 4
  sll $a0, $a0, 4
  sra $a1, $s2, 4
  sll $a1, $a1, 4

  lw $t3, mario.big
  beq $t3, $zero, main.jumping_falling.collision_check.up.small
  addi $a1, $a1, -16

main.jumping_falling.collision_check.up.small:
  la $t0, bricks
  add $t4, $s1, $s5
  addi $t4, $t4, 8
  li $t3, 8
  beq $t2, 16, main.jumping_falling.collision_check.up.brick_right_edge
  beq $t2, -16, main.jumping_falling.collision_check.up.brick_left_edge
  j main.jumping_falling.collision_check.up.brick
main.jumping_falling.collision_check.up.brick_right_edge:
  andi $t4, $t4, 15 

  move $t8, $a0
  li $a0, 'G'
  li $v0, 11
  syscall
  move $a0, $t4
  li $v0, 1
  syscall
  move $a0, $t8

  blt $t4, 8, main.jumping_falling.collision_check.up.brick
  li $t3, 0
  j main.jumping_falling.collision_check.up.brick

main.jumping_falling.collision_check.up.brick_left_edge:
  andi $t4, $t4, 15 

  bge $t4, 8, main.jumping_falling.collision_check.up.brick
  li $t3, 16
  j main.jumping_falling.collision_check.up.brick

main.jumping_falling.collision_check.up.brick:
  add $t1, $s1, $s5
  add $t1, $t1, $t3
  sra $t1, $t1, 3
  sll $t2, $a1, 1
  add $t0, $t0, $t1
  add $t0, $t0, $t2
  lbu $t1, 0($t0)
  andi $t7, $t1, 0x1f
  beq $t7, 1, main.jumping_falling.collision_check.up.brick_hit_left
  beq $t7, 2, main.jumping_falling.collision_check.up.brick_hit_right
  beq $t7, 3, main.jumping_falling.collision_check.up.question_block_hit_left
  beq $t7, 4, main.jumping_falling.collision_check.up.question_block_hit_right
  beq $t7, 5, main.jumping_falling.collision_check.up.empty_question_block_hit_left
  beq $t7, 6, main.jumping_falling.collision_check.up.empty_question_block_hit_right
  beq $t7, 7, main.jumping_falling.collision_check.up.coin_brick_hit_left
  beq $t7, 8, main.jumping_falling.collision_check.up.coin_brick_hit_right
  beq $t7, 9, main.jumping_falling.collision_check.up.powerup_brick_hit_left
  beq $t7, 10, main.jumping_falling.collision_check.up.powerup_brick_hit_right
  j main.jumping_falling.collision_check.up.show

main.jumping_falling.collision_check.up.brick_hit_left:
  lb $t1, 0($s4)

  move $t8, $a0
  li $a0, 'L'
  li $v0, 11
  syscall
  move $a0, $t1
  li $v0, 1
  syscall
  move $a0, $t8

  addi $a0, $a0, 8
  lw $t2, mario.big
  beq $t2, $zero, main.jumping_falling.collision_check.up.brick_hit_add_interaction
  sb $zero, 0($t0)
  sb $zero, 1($t0)
  j main.jumping_falling.collision_check.up.brick_break.left

main.jumping_falling.collision_check.up.brick_hit_right:
  lb $t1, 0($s4)

  move $t8, $a0
  li $a0, 'R'
  li $v0, 11
  syscall
  move $a0, $t1
  li $v0, 1
  syscall
  move $a0, $t8

  addi $a0, $a0, -8
  lw $t2, mario.big
  beq $t2, $zero, main.jumping_falling.collision_check.up.brick_hit_add_interaction
  sb $zero, -1($t0)
  sb $zero, 0($t0)
  j main.jumping_falling.collision_check.up.brick_break.right

main.jumping_falling.collision_check.up.question_block_hit_left:
  la $t0, bricks
  add $t2, $s1, $s5
  sra $t2, $t2, 3
  sll $t3, $a1, 1
  add $t0, $t0, $t2
  add $t0, $t0, $t3
  li $t1, 5
  sb $t1, 1($t0)
  li $t1, 6
  sb $t1, 2($t0)

  la $v0, mushroom.interaction
  lw $t0, mario.big
  beq $t0, $zero, main.jumping_falling.collision_check.up.question_block_hit_left.mush
  la $v0, fire_flower.interaction
main.jumping_falling.collision_check.up.question_block_hit_left.mush:
  addi $a0, $a0, 8
  move $a2, $zero
  li $a3, 1 
  jal interactions.add
  
  j main.jumping_falling.collision_check.up.show_and_zero_y_speed

main.jumping_falling.collision_check.up.question_block_hit_right:
  la $t0, bricks
  add $t2, $s1, $s5
  sra $t2, $t2, 3
  sll $t3, $a1, 1
  add $t0, $t0, $t2
  add $t0, $t0, $t3
  li $t1, 5
  sb $t1, 0($t0)
  li $t1, 6
  sb $t1, 1($t0)

  la $v0, mushroom.interaction
  lw $t0, mario.big
  beq $t0, $zero, main.jumping_falling.collision_check.up.question_block_hit_right.mush
  la $v0, fire_flower.interaction
main.jumping_falling.collision_check.up.question_block_hit_right.mush:
  addi $a0, $a0, -8
  move $a2, $zero
  li $a3, -1
  jal interactions.add
  
  j main.jumping_falling.collision_check.up.show_and_zero_y_speed

main.jumping_falling.collision_check.up.coin_brick_hit_left:
  lw $t0, coins
  addi $t0, $t0, 1
  sw $t0, coins

  la $t0, bricks
  add $t2, $s1, $s5
  sra $t2, $t2, 3
  sll $t3, $a1, 1
  add $t0, $t0, $t2
  add $t0, $t0, $t3
  li $t1, 5
  sb $t1, 1($t0)
  li $t1, 6
  sb $t1, 2($t0)

  la $v0, coin.interaction.bounce
  addi $a0, $a0, 8
  addi $a1, $a1, -16
  li $a2, -40
  jal interactions.add
  
  addi $a1, $a1, 16
  j main.jumping_falling.collision_check.up.empty_question_block.bounce

main.jumping_falling.collision_check.up.coin_brick_hit_right:
  lw $t0, coins
  addi $t0, $t0, 1
  sw $t0, coins

  la $t0, bricks
  add $t2, $s1, $s5
  sra $t2, $t2, 3
  sll $t3, $a1, 1
  add $t0, $t0, $t2
  add $t0, $t0, $t3
  li $t1, 5
  sb $t1, 0($t0)
  li $t1, 6
  sb $t1, 1($t0)

  la $v0, coin.interaction.bounce
  addi $a0, $a0, -8
  addi $a1, $a1, -16
  li $a2, -40
  jal interactions.add

  addi $a1, $a1, 16
  j main.jumping_falling.collision_check.up.empty_question_block.bounce

main.jumping_falling.collision_check.up.powerup_brick_hit_left:
  la $t0, bricks
  add $t2, $s1, $s5
  sra $t2, $t2, 3
  sll $t3, $a1, 1
  add $t0, $t0, $t2
  add $t0, $t0, $t3
  li $t1, 5
  sb $t1, 1($t0)
  li $t1, 6
  sb $t1, 2($t0)

  la $v0, mushroom.interaction
  lw $t0, mario.big
  beq $t0, $zero, main.jumping_falling.collision_check.up.powerup_brick_hit_left.mush
  la $v0, fire_flower.interaction
main.jumping_falling.collision_check.up.powerup_brick_hit_left.mush:
  addi $a0, $a0, 8
  move $a2, $zero
  li $a3, 1 
  jal interactions.add
  
  j main.jumping_falling.collision_check.up.empty_question_block.bounce

main.jumping_falling.collision_check.up.powerup_brick_hit_right:
  la $t0, bricks
  add $t2, $s1, $s5
  sra $t2, $t2, 3
  sll $t3, $a1, 1
  add $t0, $t0, $t2
  add $t0, $t0, $t3
  li $t1, 5
  sb $t1, 0($t0)
  li $t1, 6
  sb $t1, 1($t0)

  la $v0, mushroom.interaction
  lw $t0, mario.big
  beq $t0, $zero, main.jumping_falling.collision_check.up.powerup_brick_hit_right.mush
  la $v0, fire_flower.interaction
main.jumping_falling.collision_check.up.powerup_brick_hit_right.mush:
  addi $a0, $a0, -8
  move $a2, $zero
  li $a3, -1
  jal interactions.add
  
  j main.jumping_falling.collision_check.up.empty_question_block.bounce

main.jumping_falling.collision_check.up.brick_hit_add_interaction:
  move $a2, $zero
  la $v0, brick.interaction
  jal interactions.add
  j main.jumping_falling.collision_check.up.show_and_zero_y_speed


main.jumping_falling.collision_check.up.brick_break.left:
  li $t1, 16
  lb $t2, 0($s4)
  beq $t2, 1, main.jumping_falling.collision_check.up.brick_break.left.check_right
  li $t1, 0
main.jumping_falling.collision_check.up.brick_break.left.check_right:
  sb $t1, 0($s4)

  li $t1, -16
  lb $t2, 1($s4)
  beq $t2, 0, main.jumping_falling.collision_check.up.brick_break.add_interaction
  beq $t2, 1, main.jumping_falling.collision_check.up.brick_break.left.final
  li $t1, 0
main.jumping_falling.collision_check.up.brick_break.left.final:
  sb $t1, 1($s4)
  j main.jumping_falling.collision_check.up.brick_break.add_interaction


main.jumping_falling.collision_check.up.brick_break.right:
  li $t1, -16
  lb $t2, 0($s4)
  beq $t2, 1, main.jumping_falling.collision_check.up.brick_break.right.check_left
  li $t1, 0
main.jumping_falling.collision_check.up.brick_break.right.check_left:
  sb $t1, 0($s4)

  li $t1, 16
  lb $t2, -1($s4)
  beq $t2, 0, main.jumping_falling.collision_check.up.brick_break.add_interaction
  beq $t2, 1, main.jumping_falling.collision_check.up.brick_break.right.final
  li $t1, 0
main.jumping_falling.collision_check.up.brick_break.right.final:
  sb $t1, -1($s4)

main.jumping_falling.collision_check.up.brick_break.add_interaction:
  move $a2, $zero
  move $a3, $zero
  la $v0, brick.interaction.break
  jal interactions.add
  j main.jumping_falling.collision_check.up.show_and_zero_y_speed

main.jumping_falling.collision_check.up.empty_question_block_hit_left:
  addi $a0, $a0, 8
  j main.jumping_falling.collision_check.up.empty_question_block.bounce

main.jumping_falling.collision_check.up.empty_question_block_hit_right:
  addi $a0, $a0, -8

main.jumping_falling.collision_check.up.empty_question_block.bounce:
  move $a2, $zero
  la $v0, question_block.interaction.bounce
  jal interactions.add

main.jumping_falling.collision_check.up.show_and_zero_y_speed:
  move $s0, $zero
  move $s3, $zero
  move $s7, $s2
main.jumping_falling.collision_check.up.show:
  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.clear_image

  move $s2, $s7
  add $s1, $s1, $s5
  add $s2, $s2, $s3

  lw $t0, mario.direction
  lw $a0, mario.sprite.jump
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  lw $a0, mario.x
  lw $a1, mario.y
  addi $a0, $a0, -8
  addi $a1, $a1, -8
  li $a2, 48
  li $a3, 32
  jal graphics.show_area

  sw $s1, mario.x
  sw $s2, mario.y

  sw $s0, mario.speed_y
  bne $s0, $zero, main.jumping_falling.collision_check.horizontal
  j main.loop

main.jumping_falling.collision_check.down:
  add $t0, $s1, $s5
  addi $t0, $t0, 8
  add $t1, $s2, $s3
  sra $t0, $t0, 4
  sra $t1, $t1, 4
  sll $t1, $t1, 4
  la $t2, collision_boxes
  add $t2, $t2, $t0
  add $t2, $t2, $t1
  addi $t2, $t2, 32
  lb $t2, 0($t2)
  beq $t2, 0, main.jumping_falling.collision_check.horizontal
  beq $t2, 1, main.jumping_falling.collision_check.down.collided
  andi $t0, $s2, 15
  blt $t0, 4, main.jumping_falling.collision_check.down.collided
  j main.jumping_falling.collision_check.horizontal

main.jumping_falling.collision_check.down.collided:
  andi $t0, $s2, 15
  slti $t0, $t0, 1
  sra $s2, $s2, 4
  addi $s2, $s2, 1
  sub $s2, $s2, $t0
  sll $s2, $s2, 4

  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.clear_image

  add $s1, $s1, $s5

  lw $t0, mario.direction
  lw $a0, mario.sprite.jump
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  lw $a0, mario.x
  lw $a1, mario.y
  addi $a0, $a0, -8
  addi $a1, $a1, -8
  li $a2, 48
  li $a3, 32
  jal graphics.show_area

  sw $s1, mario.x
  sw $s2, mario.y

  sw $zero, mario.speed_y
  j main.loop

main.jumping_falling.collision_check.horizontal:
  blt $s5, $zero, main.jumping_falling.collision_check.left
  blt $zero, $s5, main.jumping_falling.collision_check.right
  j main.jumping_falling.no_collision

main.jumping_falling.collision_check.left:
  add $t0, $s1, $s5
  addi $t0, $t0, 8
  add $t1, $s2, $s3
  sra $t0, $t0, 4
  addi $t0, $t0, 1
  sra $t1, $t1, 4
  sll $t1, $t1, 4
  la $t2, collision_boxes
  add $t2, $t2, $t0
  add $t2, $t2, $t1
  addi $t2, $t2, 15
  lb $t2, 0($t2)
  sra $t3, $t2, 1
  bne $t2, $zero, main.jumping_falling.collision_check.left.collided
  j main.jumping_falling.no_collision

main.jumping_falling.collision_check.left.collided:
  li $t0, 1
  sw $t0, mario.collided_horizontally
  andi $t0, $s1, 15
  slti $t0, $t0, 1
  sra $s1, $s1, 4
  addi $s1, $s1, 1
  sub $s1, $s1, $t0
  sll $s1, $s1, 4
  sub $s1, $s1, $t3

  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.clear_image

  add $s2, $s2, $s3

  lw $t0, mario.direction
  lw $a0, mario.sprite.jump
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  lw $a0, mario.x
  lw $a1, mario.y
  addi $a0, $a0, -8
  addi $a1, $a1, -8
  li $a2, 48
  li $a3, 32
  jal graphics.show_area

  sw $s1, mario.x
  sw $s2, mario.y
  sw $zero, mario.speed_x
  j main.loop

main.jumping_falling.collision_check.right:
  add $t0, $s1, $s5
  addi $t0, $t0, 8
  add $t1, $s2, $s3
  sra $t0, $t0, 4
  addi $t0, $t0, -1
  sra $t1, $t1, 4
  sll $t1, $t1, 4
  la $t2, collision_boxes
  add $t2, $t2, $t0
  add $t2, $t2, $t1
  addi $t2, $t2, 17
  lb $t2, 0($t2)
  sra $t3, $t2, 1
  bne $t2, $zero, main.jumping_falling.collision_check.right.collided
  j main.jumping_falling.no_collision

main.jumping_falling.collision_check.right.collided:
  li $t0, 1
  sw $t0, mario.collided_horizontally
  andi $t0, $s1, 15
  slti $t0, $t0, 1
  sra $s1, $s1, 4
  sub $s1, $s1, $t0
  sll $s1, $s1, 4
  sub $s1, $s1, $t3

  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.clear_image

  add $s2, $s2, $s3

  lw $t0, mario.direction
  lw $a0, mario.sprite.jump
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  lw $a0, mario.x
  lw $a1, mario.y
  addi $a0, $a0, -8
  addi $a1, $a1, -8
  li $a2, 48
  li $a3, 32
  jal graphics.show_area

  sw $s1, mario.x
  sw $s2, mario.y
  sw $zero, mario.speed_x
  j main.loop

  
main.jumping_falling.no_collision:
  add $s1, $s1, $s5
  add $s2, $s2, $s3
  blt $s1, 0, main.jumping_falling.left_screen_extreme
  bge $s1, 240, main.jumping_falling.right_screen_extreme
  j main.jumping_falling.movement

main.jumping_falling.left_screen_extreme:
  move $s1, $zero
  move $s5, $zero
  j main.jumping_falling.movement

main.jumping_falling.right_screen_extreme:
  li $s1, 240
  move $s5, $zero

main.jumping_falling.movement:
  sw $s1, mario.x
  sw $s2, mario.y
  
  la $a0, sprite.bin.Sprites.Mario.Jump
  li $a1, 2
  sub $a2, $s1, $s5
  sub $a3, $s2, $s3
  jal graphics.clear_image

  lw $t0, mario.direction
  lw $a0, mario.sprite.jump
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  blt $s3, $zero, main.jumping_falling.negative_speed_y
  sub $a1, $s2, $s3
  addi $a2, $s3, 32
  j main.jumping_falling.test_speed_x

main.jumping_falling.negative_speed_y:
  move $a1, $s2
  neg $a2, $s3
  addi $a2, $a2, 32 

main.jumping_falling.test_speed_x:
  blt $s5, $zero, main.jumping_falling.negative_speed_x
  sub $a0, $s1, $s5
  addi $a3, $s5, 16
  j main.jumping_falling.show_graphics

main.jumping_falling.negative_speed_x:
  move $a0, $s1
  neg $a3, $s5
  addi $a3, $a3, 16

main.jumping_falling.show_graphics:
  jal graphics.show_area
  j main.loop
  
main.ground:  
  sw $zero, mario.collided_horizontally
  lw $t0, mario.speed_x
  bne $t0, $zero, main.switch_animation.running

  lw $t1, mario.animation.stand
  lw $t0, mario.animation
  beq $t0, $t1, main.loop.update_animation
  sw $t1, mario.animation
  sw $zero, mario.animation_frame

  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.clear_image

  lw $a0, mario.sprite.stand
  lw $t0, mario.direction
  add $a0, $a0, $t0
  li $a1, 2
  lw $a2, mario.x
  lw $a3, mario.y
  jal graphics.mario.load_image

  lw $a0, mario.x
  lw $a1, mario.y
  li $a2, 32
  li $a3, 16
  jal graphics.show_area

  j main.loop.update_animation

main.switch_animation.running:
  lw $t1, mario.animation.run
  lw $t0, mario.animation
  beq $t0, $t1, main.loop.update_animation
  sw $t1, mario.animation
  sw $zero, mario.animation_frame
  
main.loop.update_animation:
  lw $t0, mario.animation
  la $t1, mario.animation_max
  add $t1, $t1, $t0
  lbu $t1, 0($t1)
  sll $t0, $t0, 6
  la $t2, mario.animations
  add $t0, $t0, $t2
  lw $t2, mario.animation_frame
  addi $t2, $t2, 1
  blt $t2, $t1, main.loop.update_animation.b
  li $t2, 0
main.loop.update_animation.b:
  sw $t2, mario.animation_frame
  sra $t2, $t2, 2
  sll $t2, $t2, 2
  add $t0, $t0, $t2
  lw $t0, 0($t0)
  sw $t0, mario.sprite

main.after_animation_processing:
main.loop.read_input:
  move $s0, $zero
  lw $t0, keyboard.ready_bit
  bne $t0, $zero, main.loop.has_input
  lw $t0, no_input_timer
  addi $s0, $t0, 1
  move $t0, $zero
  add $t0, $t0, $t2
  bge $s0, 3, main.loop.with_input
  lw $t0, keyboard.last_input
main.loop.has_input:
  lw $t0, keyboard.last_input
main.loop.with_input:
  li $s4, 1
  li $s7, 8
  beq $t0, 'd', main.go_right
  beq $t0, 'D', main.go_right.run
  li $s7, -7
  beq $t0, 'a', main.go_left
  beq $t0, 'A', main.go_left.run
  beq $t0, 'k', main.start_jump
  beq $t0, 'K', main.start_jump
  beq $t0, ' ', main.start_jump
  beq $t0, 'j', main.throw_fireball
  beq $t0, 'J', main.throw_fireball
main.loop.no_input:
  lw $t0, no_input_timer
  addi $t1, $t0, 1
  sw $t1, no_input_timer
  blt $t0, 2, main.loop

  lw $t0, mario.speed_x
  beq $t0, $zero, main.loop
  bltz $t0, main.loop.negative_speed
  addi $t0, $t0, -1
  sw $t0, mario.speed_x
  bne $t0, $zero, main.go_right.no_speed_change
  j main.loop
main.loop.negative_speed:
  addi $t0, $t0, 1
  sw $t0, mario.speed_x
  bne $t0, $zero, main.go_left.no_speed_change
  j main.loop

main.start_jump:
  li $t0, 4
  sw $t0, no_input_timer
  li $t0, -24
  sw $t0, mario.speed_y
  j main.loop

main.throw_fireball:
  li $t0, 4
  sw $t0, no_input_timer
  lw $t0, mario.fire_flower
  beq $t0, $zero, main.loop.no_input
  lw $t0, fireball.count
  bge $t0, 2, main.loop.no_input
  jal main.throw_fireball.func
  j main.loop

main.throw_fireball.func:
  addi $sp, $sp, -4
  sw $ra, 0($sp)
  lw $t0, fireball.count
  addi $t0, $t0, 1
  sw $t0, fireball.count
  lw $t0, mario.direction
  lw $t1, mario.x
  beq $t0, $zero, main.throw_fireball.right

main.throw_fireball.left:
  addi $a0, $t1, -16
  li $a3, -2
  j main.throw_fireball.add_interaction

main.throw_fireball.right:
  addi $a0, $t1, 16
  li $a3, 2
  
main.throw_fireball.add_interaction:
  la $v0, fireball.interaction
  lw $a1, mario.y
  addi $a1, $a1, 8
  li $a2, 8
  jal interactions.add

  sw $zero, mario.animation
  li $t1, 8
  sw $t1, mario.fire_throw_frame
  li $t1, 9
  sw $t1, mario.animation.stand
  li $t1, 10
  sw $t1, mario.animation.run
  li $t1, 11
  sw $t1, mario.animation.jump
  la $t1, sprite.bin.Sprites.Mario.ThrowFire
  sw $t1, mario.sprite.stand
  la $t1, sprite.bin.Sprites.Mario.ThrowFireJump
  sw $t1, mario.sprite.jump
  lw $ra, 0($sp)
  addi $sp, $sp, 4
  jr $ra

main.go_right.run:
  li $s7, 16
main.go_right:
  sw $s0, no_input_timer
  lw $s3, mario.speed_x
  bge $s3, $s7, main.go_right.no_speed_change
  addi $s3, $s3, 1
  sw $s3, mario.speed_x
  beq $s3, $zero, main.loop
  bltz $s3, main.go_left.no_speed_change
  
main.go_right.no_speed_change:
  lw $s3, mario.speed_x
  sra $s3, $s3, 2
  bge $s3, 1, main.go_right.go
  blt $s3, 0, main.go_right.go
  li $s3, 1
main.go_right.go:
  lw $s1, mario.x
  lw $s2, mario.y
  add $s1, $s1, $s3
  blt $s1, 240, main.go_right.allowed

  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  sub $a2, $s1, $s3
  move $a3, $s2
  jal graphics.clear_image

  sub $a0, $s1, $s3
  addi $a0, $a0, -8
  move $a1, $s2
  li $a2, 40
  li $a3, 8
  jal graphics.show_area

  li $s1, 240
  move $s3, $zero

main.go_right.allowed:
  sw $s1, mario.x

  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  sub $a2, $s1, $s3
  move $a3, $s2
  jal graphics.clear_image

  beq $s3, $zero, main.go_right.no_direction_change
  slt $t0, $s3, $zero 
  sw $t0, mario.direction

main.go_right.no_direction_change:
  lw $t0, mario.direction
  lw $a0, mario.sprite
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  sub $a0, $s1, $s3
  move $a1, $s2
  li $a2, 32
  addi $a3, $s3, 16
  jal graphics.show_area

  j main.loop

main.go_left.run:
  li $s7, -15
main.go_left:
  sw $s0, no_input_timer
  lw $s3, mario.speed_x
  blt $s3, $s7, main.go_left.no_speed_change
  addi $s3, $s3, -1
  sw $s3, mario.speed_x
  sra $s3, $s3, 2
  beq $s3, $zero, main.loop
  bgez $s3, main.go_right.no_speed_change

main.go_left.no_speed_change:
  lw $s3, mario.speed_x
  sra $s3, $s3, 2
  bge $s3, 1, main.go_left.go
  blt $s3, 0, main.go_left.go
  li $s3, 1
main.go_left.go:
  lw $s1, mario.x
  lw $s2, mario.y
  add $s1, $s1, $s3
  bge $s1, 0, main.go_left.allowed

  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  sub $a2, $s1, $s3
  move $a3, $s2
  jal graphics.clear_image

  sub $a0, $s1, $s3
  addi $a0, $a0, 16
  move $a1, $s2
  li $a2, 40
  li $a3, 8
  jal graphics.show_area

  move $s1, $zero
  move $s3, $zero

main.go_left.allowed:
  sw $s1, mario.x

  la $a0, sprite.bin.Sprites.Mario.Standing
  li $a1, 2
  sub $a2, $s1, $s3
  move $a3, $s2
  jal graphics.clear_image

  beq $s3, $zero, main.go_right.no_direction_change
  slt $t0, $s3, $zero 
  sw $t0, mario.direction
main.go_left.no_direction_change:
  lw $t0, mario.direction
  lw $a0, mario.sprite
  add $a0, $a0, $t0
  li $a1, 2
  move $a2, $s1
  move $a3, $s2
  jal graphics.mario.load_image

  move $a0, $s1
  move $a1, $s2
  li $a2, 32
  neg $a3, $s3
  addi $a3, $a3, 16
  jal graphics.show_area

  j main.loop

main.return:
  lw $ra, 0($sp)
  add $sp, $sp, 4
  jr $ra

.data
mario.x: .word 120
mario.y: .word 192
mario.speed_x: .word 0
mario.speed_y: .word 0
mario.direction: .word 0
mario.big: .word 0
mario.fire_flower: .word 0
mario.sprite: .word sprite.bin.Sprites.Mario.Standing
mario.animation: .word 0
mario.animations:
  .word sprite.bin.Sprites.Mario.Standing 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word sprite.bin.Sprites.Mario.Run1 sprite.bin.Sprites.Mario.Run2 sprite.bin.Sprites.Mario.Run3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word sprite.bin.Sprites.Mario.StandingSuper 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word sprite.bin.Sprites.Mario.RunSuper1 sprite.bin.Sprites.Mario.RunSuper2 sprite.bin.Sprites.Mario.RunSuper3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word sprite.bin.Sprites.Mario.Jump 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word sprite.bin.Sprites.Mario.JumpSuper 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word sprite.bin.Sprites.Mario.StandingFire 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word sprite.bin.Sprites.Mario.RunFire1 sprite.bin.Sprites.Mario.RunFire2 sprite.bin.Sprites.Mario.RunFire3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word sprite.bin.Sprites.Mario.JumpFire 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word sprite.bin.Sprites.Mario.ThrowFire 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
  .word sprite.bin.Sprites.Mario.ThrowFire sprite.bin.Sprites.Mario.ThrowFire2 sprite.bin.Sprites.Mario.ThrowFire3 0 0 0 0 0 0 0 0 0 0 0 0 0
  .word sprite.bin.Sprites.Mario.ThrowFireJump 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 
mario.animation_max: .byte 4 12 4 12 4 4 4 12 4 4 12 4
mario.animation_frame: .word 0
mario.animation.stand: .word 0
mario.animation.run: .word 1
mario.animation.jump: .word 4
mario.sprite.stand: .word sprite.bin.Sprites.Mario.Standing
mario.sprite.jump: .word sprite.bin.Sprites.Mario.Jump
mario.grow_frame: .word 0
mario.fire_throw_frame: .word 0
mario.shrink_frame: .word 0
mario.grow_animation:
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.StandingSuper
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.StandingSuper
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing

mario.shrink_animation:
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.StandingSuper
  .word sprite.bin.Sprites.Mario.Standing
  .word sprite.bin.Sprites.Mario.StandingSuper
  .word sprite.bin.Sprites.Mario.Growth
  .word sprite.bin.Sprites.Mario.Standing

mario.flash_animation:
  .word sprite.bin.Sprites.Mario.Star.Palette2.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette1.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette3.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette2.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette1.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette3.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette2.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette1.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette3.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette2.JumpSuper
  .word sprite.bin.Sprites.Mario.Star.Palette1.JumpSuper

mario.collided_horizontally: .word 0
mario.invulnerability: .word 0
mario.last_sprite: .word sprite.bin.Sprites.Mario.Standing
mario.death_frame: .word 0

collision_boxes: .space 256
bricks: .space 512
no_input_timer: .word 0
frame_count: .word 0
return_to_loop_start: .word 0
keyboard.ready_bit: .word 0
keyboard.last_input: .word 0
