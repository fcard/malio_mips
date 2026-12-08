.text
coin.interaction.animate:
  addi $sp, $sp, -20
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $v0
  move $s3, $a2

  lw $t0, mario.x
  lw $t1, mario.y
  addi $t1, $t1, 16
  sub $t0, $s0, $t0
  sub $t1, $s1, $t1
  mul $t0, $t0, $t0
  mul $t1, $t1, $t1
  add $t0, $t0, $t1
  bge $t0, 256,  coin.interaction.animate.continue

  lw $t0, coins
  addi $t0, $t0, 1
  sw $t0, coins

  la $a0, sprite.bin.Sprites.PowerUps.coinb1
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.clear_image

  move $a0, $s0
  move $a1, $s1
  li $a2, 16
  li $a3, 16
  jal graphics.show_area

  move $a0, $s2
  jal interactions.remove
  j coin.interaction.animate.return

coin.interaction.animate.continue:
  lw $t0, frame_count
  li $t1, 48
  div $t0, $t1
  mfhi $t0

  blt $t0, 12, coin.interaction.animate.frame1
  blt $t0, 24, coin.interaction.animate.frame2
  blt $t0, 36, coin.interaction.animate.frame3
  la $a0, sprite.bin.Sprites.PowerUps.coinb2
  j coin.interaction.animate.show

coin.interaction.animate.frame1:
  la $a0, sprite.bin.Sprites.PowerUps.coinb1
  j coin.interaction.animate.show

coin.interaction.animate.frame2:
  la $a0, sprite.bin.Sprites.PowerUps.coinb2
  j coin.interaction.animate.show

coin.interaction.animate.frame3:
  la $a0, sprite.bin.Sprites.PowerUps.coinb3

coin.interaction.animate.show:
  beq $s3, $a0, coin.interaction.animate.return
  sw $a0, 12($s2)
  li $a1, 1
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  move $a0, $s0
  move $a1, $s1
  li $a2, 16
  li $a3, 12
  jal graphics.show_area

coin.interaction.animate.return:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  addi $sp, $sp, 20
  jr $ra

coin.interaction.bounce:
  addi $sp, $sp, -24
  sw $ra, 0($sp)
  sw $s0, 4($sp)
  sw $s1, 8($sp)
  sw $s2, 12($sp)
  sw $s3, 16($sp)
  sw $s4, 20($sp)

  move $s0, $a0
  move $s1, $a1
  move $s2, $v0
  move $s3, $a2

  addi $s3, $s3, 2
  sw $s3, 12($s2)
  sra $s3, $s3, 3
  add $s1, $s1, $s3
  sw $s1, 8($s2)
  blt $s3, 5, coin.interaction.bounce.continue

  move $a0, $s2
  jal interactions.remove

  la $a0, sprite.bin.Sprites.PowerUps.coin1
  li $a1, 2
  move $a2, $s0
  sub $a3, $s1, $s3
  jal graphics.clear_image

  move $a0, $s0
  addi $a1, $s1, -5
  li $a2, 28
  li $a3, 16
  jal graphics.show_area

  j coin.interaction.bounce.return
  

coin.interaction.bounce.continue:
  lw $t0, frame_count
  andi $t0, 31

  blt $t0, 8, coin.interaction.bounce.frame1
  blt $t0, 16, coin.interaction.bounce.frame2
  blt $t0, 24, coin.interaction.bounce.frame3
  la $a0, sprite.bin.Sprites.PowerUps.coin4
  j coin.interaction.bounce.show

coin.interaction.bounce.frame1:
  la $a0, sprite.bin.Sprites.PowerUps.coin1
  j coin.interaction.bounce.show

coin.interaction.bounce.frame2:
  la $a0, sprite.bin.Sprites.PowerUps.coin2
  j coin.interaction.bounce.show

coin.interaction.bounce.frame3:
  la $a0, sprite.bin.Sprites.PowerUps.coin3

coin.interaction.bounce.show:
  move $s4, $a0
  li $a1, 2
  move $a2, $s0
  sub $a3, $s1, $s3
  jal graphics.clear_image

  move $a0, $s4
  li $a1, 2
  move $a2, $s0
  move $a3, $s1
  jal graphics.load_image

  move $a0, $s0
  addi $a1, $s1, -5
  li $a2, 28
  li $a3, 16
  jal graphics.show_area

coin.interaction.bounce.return:
  lw $ra, 0($sp)
  lw $s0, 4($sp)
  lw $s1, 8($sp)
  lw $s2, 12($sp)
  lw $s3, 16($sp)
  lw $s4, 20($sp)
  addi $sp, $sp, 24
  jr $ra

