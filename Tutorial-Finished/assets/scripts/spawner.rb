# frozen_string_literal: true

class Spawner < Borek::Scriptable
  include Node

  def on_create
    @wait = 0

    file = BFile.open(level_path, 'r')
    @code = YAML.parse(file).to_rb
    @ip = 0
  end

  def on_update(delta)
    return @wait -= delta * 1000 if @wait.positive?

    while @wait <= 0
      return if @ip >= @code.size

      cmd = @code[@ip]

      case cmd['code'].to_sym
      when :wait
        @wait = cmd['val']
      when :summon
        instance = asset('enemy.scn').create
        instance.parent = root.find_child('Enemies')
        instance.position = Vec2[cmd['x'], cmd['y']]
        instance.dest_x = cmd['dest_x']
        instance.dest_y = cmd['dest_y']
      end

      @ip += 1
    end
  end
end
