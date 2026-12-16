"""Select Traffic when the PSA camera reports LKA or LPA enabled."""


def qualified(CP) -> bool:
  return bool(CP.brand == 'psa' and CP.openpilotLongitudinalControl and not CP.passive and not CP.dashcamOnly)


class LkaOrLpaState:
  def __init__(self):
    self.requested = False

  def update(self, CP, car_state) -> bool | None:
    """Update the requested Traffic mode from the combined LKA or LPA state."""
    status = str(getattr(car_state, 'psaLkaOrLpaState', 'unknown')) if qualified(CP) else None
    if status not in ('on', 'off'):
      status = None
    if status is not None:
      self.requested = status == 'on'
      return self.requested
    return None if self.requested else False
