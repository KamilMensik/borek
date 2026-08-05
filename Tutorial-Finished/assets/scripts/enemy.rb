# frozen_string_literal: true

class Enemy < Borek::Scriptable
  TIME_BETWEEN_SHOTS = 500

  include DynamicBody

  def on_create
    @time_to_shoot_ms = TIME_BETWEEN_SHOTS
  end

  def on_update(delta)
    if health <= 0
      root.find_child('player').score += 1
      return destroy if health <= 0
    end

    dest = Vec2[dest_x, dest_y]
    diff = position - dest

    if (diff.x.abs <= 1 && diff.y.abs <= 1)
      return unless (@time_to_shoot_ms -= delta * 1000) <= 0

      shoot
      @time_to_shoot_ms = TIME_BETWEEN_SHOTS
      return
    end

    self.position -= diff.normalize * speed * delta
  end

  def shoot
    3.times do |i|
      3.times do |j|
        next if i == 1 && j == 1

        create_bullet(Vec2[1 - i, 1 - j].normalize * 120)
      end
    end
  end

  def create_bullet(speed)
      bullet = asset('bullet_enemy.scn').create

      bullet.parent = root.find_child('Bullets')
      bullet.speed_x = speed.x
      bullet.speed_y = speed.y
      bullet.position = position + 14
  end
end
